// Ejercicio 4.3 (Práctica 2) Simular luz de vela

int ledPin = 9;

void setup() {
  pinMode(ledPin, OUTPUT);
}

void loop() {
  int brillo = random(100, 255);
  int tiempo = random(40, 150);

  analogWrite(ledPin, brillo);
  delay(tiempo);
}