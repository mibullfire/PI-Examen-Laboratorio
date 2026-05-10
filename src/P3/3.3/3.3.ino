// Ejercicio 3. Alternar dos LEDs

int pinLed0 = 11;
int pinLed1 = 12;
int pinPuls = 2;

void setup() {
  pinMode(pinLed0, OUTPUT);
  pinMode(pinLed1, OUTPUT);
  pinMode(pinPuls, INPUT);
}

void loop() {
  int estado = digitalRead(pinPuls);

  if (estado == HIGH) {
    digitalWrite(pinLed0, HIGH);
    digitalWrite(pinLed1, LOW);
  } else {
    digitalWrite(pinLed0, LOW);
    digitalWrite(pinLed1, HIGH);
  }
}