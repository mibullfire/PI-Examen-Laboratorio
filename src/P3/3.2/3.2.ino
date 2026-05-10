// Ejercicio 2: Alarma con un pulsador

int pinLed = 13;
int pinPulsador = 5;

void setup() {
  pinMode(pinLed, OUTPUT);
  pinMode(pinPulsador, INPUT);
}

void loop() {
  int estado = digitalRead(pinPulsador);

  if (estado == HIGH) digitalWrite(pinLed, LOW);
  else {
    digitalWrite(pinLed, HIGH);
    delay(200);
    digitalWrite(pinLed, LOW);
    delay(200);
  }
}
