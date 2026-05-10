// Ejercicio 3.6: Juego

/*
    Tres LEDs se encienden y apagan secuencialmente. Cuando se enciende el LED del medio (pin 6),
    el jugador debe pulsar el botón.
*/

int pinLed5 = 5;
int pinLed6 = 6;
int pinLed7 = 7;
int pinPuls = 8;

int intervalo = 200;
int ledActual = 0;
unsigned long tiempoAnterior = 0;
bool esperandoPulsacion = false;

void setup() {
  pinMode(pinLed5, OUTPUT);
  pinMode(pinLed6, OUTPUT);
  pinMode(pinLed7, OUTPUT);
  pinMode(pinPuls, INPUT);

  Serial.begin(9600);
  Serial.println("¡Juego!");
}

void loop() {
  // put your main code here, to run repeatedly:

}
