// Ejercicio 1: lectura de un pulsador. Los dos son pines digitales.

int pinLed = 13;
int pulsador = 5;


void setup() {
  pinMode(pinLed, OUTPUT);
  pinMode(pulsador, INPUT);
}

void loop() {
  int estado = digitalRead(pulsador);

  if (estado == HIGH) {
    digitalWrite(pinLed, HIGH);
  } else {
    digitalWrite(pinLed, LOW);
  }
}
