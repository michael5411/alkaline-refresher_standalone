//Auffrischgerät für Alkaline-Batterien
//Michael Klein 1-2026 - Betriebsanleitung bitte beachten.

float battU[4] = {0.0, 0.0, 0.0, 0.0}; // Batteriespannungen 1 - 4
int battrawU[4] = {0, 0, 0, 0}; // Rohwerte der Batteriespannungen 1 - 4
int battload[4] = {10, 10, 10, 10}; // Anzahl der > Ulimit-Zustände
float Ulimit = 1.7; // Batteriespannung bis zu der geladen wird

int pwrPins[] = {21,22,25,27}; // Pins für Batterieladeimpulse
int messPins[] = {36,34,39,35}; //Pins der ADCs für Spannungsmessung

void setup() {

  Serial.begin(115200); 

  for (int i=0; i<4; i++){ // I/O Ports für Pulser einstellen
    pinMode(pwrPins[i], OUTPUT);// I/O für Batterie [i]
    digitalWrite(pwrPins[i], HIGH); // Ladestrom aus
    }
}

void loop() {

  messungen(); // Batteriespannungen messen
  
  for (int j=0; j<4; j++){ // Ladeimpuls, wenn Batterie vorhanden
    if(battU[j] < Ulimit && battU[j] > 0.2 && battload[j]> 0){
      digitalWrite(pwrPins[j], LOW); // Ladestrom Batterie 1 einschalten
      delay(250); // Ladestrom 250 ms halten
      }
    digitalWrite(pwrPins[j], HIGH); // Ladestrom aus

    if(battU[j] == 0.0){
      battload[j] = 10; // Wenn Batterie fehlt oder gerade entnommen wurde
      }
    if(battU[j] >= Ulimit){
      battload[j] -= 1; // Wenn Ulimit erreicht wurde
      }
    } // Ende der for-Schleife

  messungen(); // Batteriespannungen messen

  if(battU[0]>= Ulimit || battU[1] >= Ulimit || battU[2] >= Ulimit || battU[3] >= Ulimit){
    printTable();
    }
}