# Resumen Periféricos e Interfaces – Prácticas 2, 3 y 4

---

## Índice

- [Práctica 2 – Instalación, configuración y programación de la tarjeta Arduino](#práctica-2--instalación-configuración-y-programación-de-la-tarjeta-arduino)
  - [Ej. 3.4 – Blink modificado](#ej-34--blink-modificado)
  - [Ej. 4.1 – Variar intensidad de brillo (PWM)](#ej-41--variar-intensidad-de-brillo-pwm)
  - [Ej. 4.2 – Coche fantástico](#ej-42--coche-fantástico)
  - [Ej. 4.2.1 – Coche fantástico con `for`](#ej-421--coche-fantástico-con-for)
  - [Ej. 4.2.2 – Coche fantástico con estela](#ej-422--coche-fantástico-con-estela)
  - [Ej. 4.3 – Simular luz de vela](#ej-43--simular-luz-de-vela)
  - [Ej. 4.4 – Comunicación serie: Hola Mundo](#ej-44--comunicación-serie-hola-mundo)
  - [Ej. 4.5 – Encender/apagar LED N veces](#ej-45--encenderapagar-led-n-veces)
- [Práctica 3 – Programación de la tarjeta Arduino](#práctica-3--programación-de-la-tarjeta-arduino)
  - [Ej. 1 – Lectura de un pulsador](#ej-1--lectura-de-un-pulsador)
  - [Ej. 2 – Alarma con un pulsador](#ej-2--alarma-con-un-pulsador)
  - [Ej. 3 – Alternar dos LEDs](#ej-3--alternar-dos-leds)
  - [Ej. 4 – Contador](#ej-4--contador)
  - [Ej. 5 – Juego](#ej-5--juego)
  - [Ej. 6 – Temporizador](#ej-6--temporizador)
- [Práctica 4 – Teclado Matricial con Arduino](#práctica-4--teclado-matricial-con-arduino)
  - [Ej. 1 – Teclado 2x2 con pull-up externo](#ej-1--teclado-2x2-con-pull-up-externo)
  - [Ej. 2 – Teclado 2x2 sin pull-up externo](#ej-2--teclado-2x2-sin-pull-up-externo)
  - [Ej. 3 – Teclado 2x2 con librería Keypad](#ej-3--teclado-2x2-con-librería-keypad)
  - [Ej. 4 – Teclado 4x4 sin pull-up, sin librería](#ej-4--teclado-4x4-sin-pull-up-sin-librería)
  - [Ej. 5 – Teclado 4x4 sin pull-up, con librería Keypad](#ej-5--teclado-4x4-sin-pull-up-con-librería-keypad)
  - [Ej. 6 – Sistema de contraseña con teclado 4x4](#ej-6--sistema-de-contraseña-con-teclado-4x4)
- [Extra – Referencia de funciones y cosas a tener en cuenta para el examen](#extra--referencia-de-funciones-y-cosas-a-tener-en-cuenta-para-el-examen)

---

## Práctica 2 – Instalación, configuración y programación de la tarjeta Arduino

### Ej. 3.4 – Blink modificado

**Enunciado:** Cargar el ejemplo Blink y modificarlo para que el LED esté encendido 2 s y apagado 5 s.  
**Conexiones:** LED → pin 13.

> El ejemplo Blink original usa `delay(1000)` para ON y OFF. Aquí se cambian los tiempos.

```cpp
void setup() {
  pinMode(13, OUTPUT);
}

void loop() {
  digitalWrite(13, HIGH);
  delay(2000); // encendido 2 s
  digitalWrite(13, LOW);
  delay(5000); // apagado 5 s
}
```

---

### Ej. 4.1 – Variar intensidad de brillo (PWM)

**Enunciado:** Variar el brillo de un LED desde mínimo (0) a máximo (255) y viceversa, en incrementos/decrementos de 5, con retardo de 100 ms.  
**Conexiones:** LED → pin 9 (pin PWM).

> `analogWrite` solo funciona en pines PWM: 3, 5, 6, 9, 10, 11.

```cpp
int ledPin = 9;

void setup() {
  pinMode(ledPin, OUTPUT);
}

void loop() {
  for (int brillo = 0; brillo <= 255; brillo += 5) {
    analogWrite(ledPin, brillo);
    delay(100);
  }
  for (int brillo = 255; brillo >= 0; brillo -= 5) {
    analogWrite(ledPin, brillo);
    delay(100);
  }
}
```

---

### Ej. 4.2 – Coche fantástico

**Enunciado:** 4 LEDs en pines 6, 7, 8, 9. Secuencia de encendido: 6→7→8→9→8→7→6→7→… (sin estela: solo un LED encendido a la vez).

```cpp
int pins[] = {6, 7, 8, 9};
int timer = 100;

void setup() {
  for (int i = 0; i < 4; i++) {
    pinMode(pins[i], OUTPUT);
  }
}

void loop() {
  // ida: 6→7→8→9
  for (int i = 0; i < 4; i++) {
    digitalWrite(pins[i], HIGH);
    delay(timer);
    digitalWrite(pins[i], LOW);
    delay(timer);
  }
  // vuelta: 8→7→6
  for (int i = 2; i > 0; i--) {
    digitalWrite(pins[i], HIGH);
    delay(timer);
    digitalWrite(pins[i], LOW);
    delay(timer);
  }
}
```

---

### Ej. 4.2.1 – Coche fantástico con `for`

**Enunciado:** Mismo efecto que 4.2 pero implementado explícitamente con bucles `for` (ya es la solución anterior). La versión sin `for` sería escribir cada `digitalWrite` por separado; la versión con `for` ya se mostró arriba.

---

### Ej. 4.2.2 – Coche fantástico con estela

**Enunciado:** Igual que 4.2 pero con efecto de estela: el LED anterior sigue encendido mientras se enciende el siguiente, generando un efecto visual más suave.

> Truco: al avanzar, encender el siguiente sin apagar el anterior; luego apagar el anterior. Así dos LEDs están encendidos a la vez brevemente.

```cpp
int pins[] = {6, 7, 8, 9};
int timer = 100;

void setup() {
  for (int i = 0; i < 4; i++) {
    pinMode(pins[i], OUTPUT);
  }
}

void apagarTodos() {
  for (int i = 0; i < 4; i++) digitalWrite(pins[i], LOW);
}

void loop() {
  // ida con estela: 6→7→8→9
  for (int i = 0; i < 3; i++) {
    digitalWrite(pins[i], HIGH);
    delay(timer);
    digitalWrite(pins[i + 1], HIGH); // encender el siguiente (estela)
    delay(timer);
    digitalWrite(pins[i], LOW);      // apagar el anterior
  }
  delay(timer);
  apagarTodos();

  // vuelta con estela: 9→8→7→6
  digitalWrite(pins[3], HIGH);
  delay(timer);
  for (int i = 3; i > 0; i--) {
    digitalWrite(pins[i - 1], HIGH); // encender el anterior (estela)
    delay(timer);
    digitalWrite(pins[i], LOW);      // apagar el actual
    delay(timer);
  }
  apagarTodos();
}
```

---

### Ej. 4.3 – Simular luz de vela

**Enunciado:** Generar un brillo y un tiempo aleatorios y asignarlos a una salida PWM, simulando el parpadeo de una vela.  
**Conexiones:** LED → pin 9 (PWM).

```cpp
int ledPin = 9;

void setup() {
  pinMode(ledPin, OUTPUT);
}

void loop() {
  int brillo = random(100, 255); // brillo aleatorio (no apagar del todo)
  int tiempo = random(40, 150);  // tiempo aleatorio entre cambios

  analogWrite(ledPin, brillo);
  delay(tiempo);
}
```

---

### Ej. 4.4 – Comunicación serie: Hola Mundo

**Enunciado:** Mostrar el mensaje "Hola Mundo" una sola vez en el monitor serie. Velocidad 9600 bps.

> `Serial.println` en `setup()` garantiza que se ejecuta una única vez.

```cpp
void setup() {
  Serial.begin(9600);
  Serial.println("Hola Mundo");
}

void loop() {
  // vacío: solo se imprime una vez
}
```

---

### Ej. 4.5 – Encender/apagar LED N veces

**Enunciado:** El usuario introduce un número por el monitor serie. El LED (pin 13) parpadea ese número de veces.

> `Serial.parseInt()` lee un entero del buffer serie. `Serial.available()` comprueba si hay datos.

```cpp
int ledPin = 13;

void setup() {
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
  Serial.println("Introduce el número de veces:");
}

void loop() {
  if (Serial.available() > 0) {
    int veces = Serial.parseInt();
    for (int i = 0; i < veces; i++) {
      digitalWrite(ledPin, HIGH);
      delay(200);
      digitalWrite(ledPin, LOW);
      delay(200);
    }
  }
}
```

---

## Práctica 3 – Programación de la tarjeta Arduino

### Ej. 1 – Lectura de un pulsador

**Enunciado:** Encender un LED cuando el pulsador esté presionado, apagarlo cuando no.  
**Conexiones:** LED → pin 13, pulsador → pin 5.

```cpp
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
```

---

### Ej. 2 – Alarma con un pulsador

**Enunciado:** Parpadear un LED cuando el pulsador NO esté presionado. Apagarlo cuando sí.  
**Conexiones:** LED → pin 13, pulsador → pin 5.

```cpp
int pinLed = 13;
int pinPulsador = 5;

void setup() {
  pinMode(pinLed, OUTPUT);
  pinMode(pinPulsador, INPUT);
}

void loop() {
  int estado = digitalRead(pinPulsador);

  if (estado == HIGH) {
    digitalWrite(pinLed, LOW);
  } else {
    digitalWrite(pinLed, HIGH);
    delay(200);
    digitalWrite(pinLed, LOW);
    delay(200);
  }
}
```

---

### Ej. 3 – Alternar dos LEDs

**Enunciado:** Pulsado → LED1 ON, LED2 OFF. Sin pulsar → LED1 OFF, LED2 ON.  
**Conexiones:** LED1 → pin 11, LED2 → pin 12, pulsador → pin 2.

```cpp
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
```

---

### Ej. 4 – Contador

**Enunciado:** Contar pulsaciones del botón y mostrarlas por el monitor serie. LED encendido mientras se pulsa.  
**Conexiones:** LED → pin 13, pulsador → pin 7.

> Se detecta solo el flanco de subida (LOW→HIGH) para contar una única vez por pulsación.

```cpp
int pinLed = 13;
int pinPul = 7;
int estadoAnterior = LOW;
int contador = 0;

void setup() {
  pinMode(pinLed, OUTPUT);
  pinMode(pinPul, INPUT);
  Serial.begin(9600);
  Serial.println("Contador iniciado. Pulsa el botón!");
}

void loop() {
  int estadoActual = digitalRead(pinPul);

  if (estadoActual == HIGH && estadoAnterior == LOW) {
    contador++;
    digitalWrite(pinLed, HIGH);
    Serial.print("Pulsaciones: ");
    Serial.println(contador);
    delay(50); // debounce
  }

  if (estadoActual == LOW && estadoAnterior == HIGH) {
    digitalWrite(pinLed, LOW);
    delay(50); // debounce
  }

  estadoAnterior = estadoActual;
}
```

---

### Ej. 5 – Juego

**Enunciado:** Tres LEDs se encienden secuencialmente. Cuando se enciende el LED del medio (pin 6), el jugador debe pulsar el botón. Si acierta, el mensaje aparece en el Serial Monitor y la velocidad aumenta (intervalo disminuye 20 ms, mínimo 10 ms → vuelve a 200 ms).  
**Conexiones:** LEDs → pines 5, 6, 7. Pulsador → pin 8.

```cpp
int pines[] = {5, 6, 7};
int pinPuls = 8;

int intervalo = 200;
int secuencia = 0;        // índice del LED activo (0,1,2)
unsigned long tiempoAnterior = 0;
bool acierto = false;

void setup() {
  for (int i = 0; i < 3; i++) pinMode(pines[i], OUTPUT);
  pinMode(pinPuls, INPUT);
  Serial.begin(9600);
  Serial.println("Juego iniciado!");
}

void loop() {
  unsigned long tiempoActual = millis();

  if (tiempoActual - tiempoAnterior >= (unsigned long)intervalo) {
    // Apagar todos
    for (int i = 0; i < 3; i++) digitalWrite(pines[i], LOW);

    // Encender el LED de la secuencia actual
    digitalWrite(pines[secuencia], HIGH);
    acierto = false;

    secuencia = (secuencia + 1) % 3;
    tiempoAnterior = tiempoActual;
  }

  // Detectar pulsación cuando el LED del medio (secuencia previa == 1) está encendido
  int ledEncendido = (secuencia + 2) % 3; // el que se encendió en el último turno
  if (ledEncendido == 1 && digitalRead(pinPuls) == HIGH && !acierto) {
    acierto = true;
    Serial.println("Acertaste! Velocidad aumentada.");
    intervalo -= 20;
    if (intervalo < 10) intervalo = 200;
  }
}
```

---

### Ej. 6 – Temporizador

**Enunciado:** Botón START (pin 7) arranca el conteo. Botón STOP (pin 8) lo para y muestra el tiempo transcurrido (horas, minutos, segundos, milisegundos) por el monitor serie.

```cpp
int pinStart = 7;
int pinStop  = 8;

bool contando = false;
unsigned long tiempoInicio = 0;

void setup() {
  pinMode(pinStart, INPUT);
  pinMode(pinStop,  INPUT);
  Serial.begin(9600);
  Serial.println("Temporizador listo. Pulsa START (pin 7).");
}

void loop() {
  if (!contando && digitalRead(pinStart) == HIGH) {
    tiempoInicio = millis();
    contando = true;
    Serial.println("Contando...");
    delay(200); // debounce
  }

  if (contando && digitalRead(pinStop) == HIGH) {
    unsigned long elapsed = millis() - tiempoInicio;
    contando = false;

    unsigned long horas  = elapsed / 3600000UL;
    elapsed %= 3600000UL;
    unsigned long minutos = elapsed / 60000UL;
    elapsed %= 60000UL;
    unsigned long segundos = elapsed / 1000UL;
    unsigned long ms = elapsed % 1000UL;

    Serial.print("Tiempo transcurrido: ");
    Serial.print(horas);    Serial.print("h ");
    Serial.print(minutos);  Serial.print("m ");
    Serial.print(segundos); Serial.print("s ");
    Serial.print(ms);       Serial.println("ms");

    delay(200); // debounce
  }
}
```

---

## Práctica 4 – Teclado Matricial con Arduino

### Concepto clave: escaneo de matriz

Un teclado matricial de N×M necesita solo N+M pines en lugar de N×M.  
**Algoritmo de escaneo:**
1. Poner todas las filas en HIGH.
2. Para cada fila: poner esa fila en LOW.
3. Leer cada columna: si columna == LOW → tecla (fila, columna) pulsada.
4. Devolver la fila a HIGH y pasar a la siguiente.

Con pull-up (externo o interno) en las columnas, el estado en reposo es HIGH. Al pulsar una tecla, la columna se conecta a la fila que está en LOW, bajando a LOW.

---

### Ej. 1 – Teclado 2x2 con pull-up externo

**Enunciado:** 4 pulsadores en matriz 2×2. Pull-up externo de 1 kΩ en columnas.  
**Conexiones:** Filas → pines 2, 3 (OUTPUT). Columnas → pines 5, 6 (INPUT).

```cpp
int filas[] = {2, 3};
int cols[]  = {5, 6};
char teclas[2][2] = {
  {'1', '2'},
  {'3', '4'}
};

void setup() {
  for (int i = 0; i < 2; i++) {
    pinMode(filas[i], OUTPUT);
    digitalWrite(filas[i], HIGH);
  }
  for (int j = 0; j < 2; j++) {
    pinMode(cols[j], INPUT); // pull-up externo con resistencia física
  }
  Serial.begin(9600);
}

void loop() {
  for (int i = 0; i < 2; i++) {
    digitalWrite(filas[i], LOW);
    for (int j = 0; j < 2; j++) {
      if (digitalRead(cols[j]) == LOW) {
        Serial.println(teclas[i][j]);
        delay(200); // debounce
      }
    }
    digitalWrite(filas[i], HIGH);
  }
}
```

---

### Ej. 2 – Teclado 2x2 sin pull-up externo

**Enunciado:** Igual que el anterior pero sin resistencias físicas. Se usan las resistencias de pull-up internas del Arduino.  
**Cambio clave:** `INPUT_PULLUP` en lugar de `INPUT`.

```cpp
int filas[] = {2, 3};
int cols[]  = {5, 6};
char teclas[2][2] = {
  {'1', '2'},
  {'3', '4'}
};

void setup() {
  for (int i = 0; i < 2; i++) {
    pinMode(filas[i], OUTPUT);
    digitalWrite(filas[i], HIGH);
  }
  for (int j = 0; j < 2; j++) {
    pinMode(cols[j], INPUT_PULLUP); // pull-up interno del Arduino
  }
  Serial.begin(9600);
}

void loop() {
  for (int i = 0; i < 2; i++) {
    digitalWrite(filas[i], LOW);
    for (int j = 0; j < 2; j++) {
      if (digitalRead(cols[j]) == LOW) {
        Serial.println(teclas[i][j]);
        delay(200);
      }
    }
    digitalWrite(filas[i], HIGH);
  }
}
```

---

### Ej. 3 – Teclado 2x2 con librería Keypad

**Enunciado:** Mismo montaje que el ejercicio 2, pero usando la librería `Keypad`.  
**Instalación:** Programa → Incluir Librería → Administrar Bibliotecas → buscar "Keypad".

```cpp
#include <Keypad.h>

const byte FILAS = 2;
const byte COLS  = 2;

char teclas[FILAS][COLS] = {
  {'1', '2'},
  {'3', '4'}
};

byte pinesFilas[FILAS] = {2, 3};
byte pinesCols[COLS]   = {5, 6};

Keypad teclado = Keypad(makeKeymap(teclas), pinesFilas, pinesCols, FILAS, COLS);

void setup() {
  Serial.begin(9600);
  Serial.println("Teclado 2x2 listo.");
}

void loop() {
  char tecla = teclado.getKey();
  if (tecla) {
    Serial.println(tecla);
  }
}
```

> La librería Keypad gestiona internamente el escaneo, el pull-up y el debounce.

---

### Ej. 4 – Teclado 4x4 sin pull-up, sin librería

**Enunciado:** Teclado de membrana 4×4. Sin pull-up externo (se usan los internos).  
**Conexiones:** Filas → pines 9, 8, 7, 6 (OUTPUT). Columnas → pines 5, 4, 3, 2 (INPUT_PULLUP).

```cpp
int filas[] = {9, 8, 7, 6};
int cols[]  = {5, 4, 3, 2};
char teclas[4][4] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

void setup() {
  for (int i = 0; i < 4; i++) {
    pinMode(filas[i], OUTPUT);
    digitalWrite(filas[i], HIGH);
  }
  for (int j = 0; j < 4; j++) {
    pinMode(cols[j], INPUT_PULLUP);
  }
  Serial.begin(9600);
}

void loop() {
  for (int i = 0; i < 4; i++) {
    digitalWrite(filas[i], LOW);
    for (int j = 0; j < 4; j++) {
      if (digitalRead(cols[j]) == LOW) {
        Serial.println(teclas[i][j]);
        delay(200);
      }
    }
    digitalWrite(filas[i], HIGH);
  }
}
```

---

### Ej. 5 – Teclado 4x4 sin pull-up, con librería Keypad

**Enunciado:** Mismo montaje hardware que el ejercicio 4, pero usando la librería `Keypad`.

```cpp
#include <Keypad.h>

const byte FILAS = 4;
const byte COLS  = 4;

char teclas[FILAS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

byte pinesFilas[FILAS] = {9, 8, 7, 6};
byte pinesCols[COLS]   = {5, 4, 3, 2};

Keypad teclado = Keypad(makeKeymap(teclas), pinesFilas, pinesCols, FILAS, COLS);

void setup() {
  Serial.begin(9600);
  Serial.println("Teclado 4x4 listo.");
}

void loop() {
  char tecla = teclado.getKey();
  if (tecla) {
    Serial.println(tecla);
  }
}
```

---

### Ej. 6 – Sistema de contraseña con teclado 4x4

**Enunciado:** Contraseña de 4 dígitos ('0'-'9'). Se leen 4 caracteres del teclado y se comparan. Si coinciden → "contraseña correcta". Si no → "contraseña incorrecta". '#' reinicia la entrada en cualquier momento. Los caracteres introducidos se muestran en el monitor serie.

```cpp
#include <Keypad.h>

const byte FILAS = 4;
const byte COLS  = 4;

char teclas[FILAS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

byte pinesFilas[FILAS] = {9, 8, 7, 6};
byte pinesCols[COLS]   = {5, 4, 3, 2};

Keypad teclado = Keypad(makeKeymap(teclas), pinesFilas, pinesCols, FILAS, COLS);

const char contrasena[] = "1234"; // contraseña definida
char entrada[5];
int indice = 0;

void setup() {
  Serial.begin(9600);
  Serial.println("Introduce contraseña de 4 dígitos:");
}

void loop() {
  char tecla = teclado.getKey();

  if (tecla) {
    if (tecla == '#') {
      indice = 0;
      Serial.println("\n[Reiniciando entrada]");
      return;
    }

    Serial.print(tecla);
    entrada[indice++] = tecla;

    if (indice == 4) {
      entrada[4] = '\0';
      Serial.println();
      if (strcmp(entrada, contrasena) == 0) {
        Serial.println("Contraseña correcta");
      } else {
        Serial.println("Contraseña incorrecta");
      }
      indice = 0;
    }
  }
}
```

---

## Extra – Referencia de funciones y cosas a tener en cuenta para el examen

### Funciones esenciales de E/S Digital

| Función | Uso |
|---|---|
| `pinMode(pin, MODE)` | Configura el pin como `INPUT`, `OUTPUT` o `INPUT_PULLUP` |
| `digitalWrite(pin, valor)` | Escribe `HIGH` o `LOW` en un pin de salida |
| `digitalRead(pin)` | Lee el valor (`HIGH`/`LOW`) de un pin de entrada |

### Funciones de E/S Analógica

| Función | Uso |
|---|---|
| `analogRead(pin)` | Lee un pin analógico (A0–A5). Devuelve 0–1023 (10 bits) |
| `analogWrite(pin, valor)` | Escribe una señal PWM (0–255) en un pin PWM (~3,5,6,9,10,11) |
| `analogReference(tipo)` | Cambia la referencia de tensión (`DEFAULT`, `INTERNAL`, `EXTERNAL`) |

### Funciones de Tiempo

| Función | Uso |
|---|---|
| `millis()` | Devuelve ms desde que arrancó el programa (`unsigned long`). Desborda en ~50 días |
| `micros()` | Devuelve µs desde el inicio. Desborda en ~70 minutos |
| `delay(ms)` | Para la ejecución N milisegundos (bloquea el procesador) |
| `delayMicroseconds(us)` | Para la ejecución N microsegundos |

### Comunicación Serie

| Función | Uso |
|---|---|
| `Serial.begin(baudios)` | Inicia el puerto serie. Baudios habituales: 9600, 115200 |
| `Serial.print(datos)` | Imprime sin salto de línea |
| `Serial.println(datos)` | Imprime con salto de línea (`\n`) |
| `Serial.available()` | Devuelve número de bytes disponibles en el buffer |
| `Serial.read()` | Lee un byte del buffer serie |

### Librería Keypad

```cpp
#include <Keypad.h>
Keypad teclado = Keypad(makeKeymap(teclas), pinesFilas, pinesCols, FILAS, COLS);
char tecla = teclado.getKey(); // devuelve 0 si no hay pulsación
```

- La librería gestiona internamente el escaneo, el debounce y el pull-up.
- No hace falta `INPUT_PULLUP` ni `delay()` manual.

### Tipos de datos importantes

| Tipo | Rango |
|---|---|
| `int` | –32768 a 32767 |
| `long` | –2147483648 a 2147483647 |
| `unsigned long` | 0 a 4294967295 → necesario para `millis()` |
| `boolean` / `bool` | `true` / `false` |
| `char` | –128 a 127 (o carácter) |
| `byte` | 0 a 255 |

### Cosas a tener en cuenta para el examen

1. **Estructura mínima de un programa Arduino:**
   ```cpp
   void setup() { /* se ejecuta UNA vez */ }
   void loop()  { /* se ejecuta en BUCLE infinito */ }
   ```

2. **INPUT vs INPUT_PULLUP:**
   - `INPUT`: estado flotante si nada conectado → lecturas erráticas.
   - `INPUT_PULLUP`: pull-up interno activo, estado en reposo = HIGH. Al pulsar (a GND) → LOW.
   - Con `INPUT_PULLUP` la lógica es **invertida**: pulsado = LOW, no pulsado = HIGH.

3. **Debounce:** Los pulsadores mecánicos generan rebotes. Se evita con `delay(50)` o `delay(200)` tras detectar una pulsación, o comparando el estado anterior con el actual (flanco).

4. **Detección de flanco (no de nivel):**
   - Guardar el `estadoAnterior` y comparar con `estadoActual`.
   - Flanco de subida: `estadoActual == HIGH && estadoAnterior == LOW` → cuenta UNA vez por pulsación.

5. **`millis()` para temporización sin bloquear:**
   - Nunca usar `delay()` cuando se necesita leer botones al mismo tiempo.
   - Patrón:
     ```cpp
     unsigned long tiempoAnterior = 0;
     if (millis() - tiempoAnterior >= intervalo) {
       tiempoAnterior = millis();
       // acción periódica
     }
     ```

6. **Teclado matricial – regla de pines (P4):**
   - Filas como `OUTPUT`, inicialmente `HIGH`.
   - Columnas como `INPUT_PULLUP`.
   - Para escanear: poner la fila en `LOW`, leer columnas (LOW = tecla pulsada), devolver a `HIGH`.

7. **`Serial.begin(9600)`** debe estar en `setup()`. Sin esto no aparece nada en el monitor serie.

8. **`unsigned long` para `millis()`:** Si se usa `int` con `millis()`, desbordará en ~32 segundos. Siempre declarar como `unsigned long`.

9. **`strcmp(a, b)`** devuelve 0 si las cadenas son iguales. Requiere que ambas estén terminadas en `\0`.

10. **Mapa de pines Arduino UNO:**
    - Digitales: 0–13 (0 y 1 son RX/TX, evitar para otros usos)
    - Analógicos: A0–A5
    - PWM: 3, 5, 6, 9, 10, 11
    - Interrupciones externas: pines 2 y 3
    - SPI: 10 (SS), 11 (MOSI), 12 (MISO), 13 (SCK)
