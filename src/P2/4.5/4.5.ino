// Ejercicio 4.5 (Práctica 2) Encender/Apagar LED un número determinado de veces

int ledPin = 13;
int veces = 0;

void setup() {
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  Serial.println("Introduce el número de veces: ");

  if (Serial.available() > 0) {
    veces = Serial.parseInt();
    for (int i = 0; i < veces; i++) {
      digitalWrite(ledPin, HIGH);
      delay(200);
      digitalWrite(ledPin, LOW);
      delay(200);
    }
  }
}