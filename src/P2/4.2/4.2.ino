// Ejercicio 4.2 (Práctica 2) Coche fantástico

// La secuencia es: 6→7→8→9→8→7→6→7→...

int pins[] = {6,7,8,9};
int timer = 100;

void setup() {
  for (int i = 0; i < 4; i++){
    pinMode(pins[i], OUTPUT);
  }
}

void loop() {
  for (int i = 0; i < 4; i++){
    digitalWrite(pins[i], HIGH);
    delay(timer);
    digitalWrite(pins[i], LOW);
    delay(timer);
  }
  for (int i = 2; i > 0; i--){
    digitalWrite(pins[i], HIGH);
    delay(timer);
    digitalWrite(pins[i], LOW);
    delay(timer);
  }
}
