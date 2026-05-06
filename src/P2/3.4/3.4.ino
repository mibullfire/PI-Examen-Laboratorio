// Ejercicio 3.4. (Práctica 2) Conectar un led al pin que considere adecuado según el código
// del ejemplo. Encender el led durante 2s y apagarlo durante 5s.

void setup() {
  pinMode(13, OUTPUT);
}

void loop() {
  digitalWrite(13, HIGH);
  delay(2000);
  digitalWrite(13, LOW);
  delay(2000);
}