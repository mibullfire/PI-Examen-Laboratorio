// Ejercicio 4: contador

int pinLed = 13;
int pinPul = 7;
int estadoAnterior = LOW;
int contador = 0;

void setup() {
  pinMode(pinLed, OUTPUT);
  pinMode(pinPul, INPUT);
  Serial.begin(9600);
  Serial.println("Contador iniciado... Pulsa el botón!");
}

void loop() {
  int estadoActual = digitalRead(pinPul);

  if (estadoActual == HIGH && estadoAnterior == LOW) {
    contador++;
    digitalWrite(pinLed, HIGH);
    Serial.print("Pulsaciones: ");
    Serial.println(contador);
    delay(50);
  }

  if (estadoActual == LOW && estadoAnterior == HIGH) {
    digitalWrite(pinLed, LOW);
    delay(50);
  }

  estadoAnterior = estadoActual;
}
