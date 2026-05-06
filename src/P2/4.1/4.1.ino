// Ejercicio 4.1 (Práctica 2) Varial la intensidad de una salida analógica (PWM)
// Incrementos y decrementos de 5, con un retardo de 100ms.

int ledPin = 9;

void setup() {
  pinMode(ledPin, OUTPUT);
}

void loop() {
  for(int brillo = 0; brillo <= 255; brillo +=5) {
    analogWrite(ledPin, brillo);
    delay(100);
  }
  for(int brillo = 255; brillo >= 0; brillo -=5) {
    analogWrite(ledPin, brillo);
    delay(100);
  }
}
