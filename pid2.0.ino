#include "FastLED.h"
#define PIN_RBGLED 4
#define NUM_LEDS 1
CRGB leds[NUM_LEDS];

#define PIN_ITR20001_LEFT   A2
#define PIN_ITR20001_MIDDLE A1
#define PIN_ITR20001_RIGHT  A0

#define PIN_Motor_STBY 3
#define PIN_Motor_AIN_1 7   // derecha: HIGH adelante
#define PIN_Motor_PWMA 5
#define PIN_Motor_BIN_1 8   // izquierda: HIGH adelante
#define PIN_Motor_PWMB 6

// ---- Ajustes ----
const int   BASE   = 240;     // velocidad base (0-255)
const float KP     = 0.25;   // sube si reacciona poco, baja si zigzaguea
const float KI     = 0.0;    // déjalo en 0 al principio
const float KD     = 4.25;   // amortigua el zigzag
const int   FONDO  = 700;    // lecturas por debajo = suelo blanco
const int   MIN_LINEA = 100; // suma mínima para decir "veo línea"

float errorPrev = 0;
float integral  = 0;
float ultimoError = 0;

void motores(int izq, int der) {
  if (izq >= 0) {
    digitalWrite(PIN_Motor_BIN_1, HIGH);
  } else {
    digitalWrite(PIN_Motor_BIN_1, LOW);
    izq = -izq;
  }
  if (izq > 255) izq = 255;
  analogWrite(PIN_Motor_PWMB, izq);

  if (der >= 0) {
    digitalWrite(PIN_Motor_AIN_1, HIGH);
  } else {
    digitalWrite(PIN_Motor_AIN_1, LOW);
    der = -der;
  }
  if (der > 255) der = 255;
  analogWrite(PIN_Motor_PWMA, der);
}

void setup() {
  Serial.begin(9600);
  pinMode(PIN_Motor_STBY, OUTPUT);
  pinMode(PIN_Motor_AIN_1, OUTPUT);
  pinMode(PIN_Motor_PWMA, OUTPUT);
  pinMode(PIN_Motor_BIN_1, OUTPUT);
  pinMode(PIN_Motor_PWMB, OUTPUT);
  digitalWrite(PIN_Motor_STBY, HIGH);

  FastLED.addLeds<NEOPIXEL, PIN_RBGLED>(leds, NUM_LEDS);
  FastLED.setBrightness(20);
}

void loop() {
  // Lectura: restamos el fondo para que el blanco valga ~0 y el negro ~300
  int l = analogRead(PIN_ITR20001_LEFT)   - FONDO;
  int m = analogRead(PIN_ITR20001_MIDDLE) - FONDO;
  int r = analogRead(PIN_ITR20001_RIGHT)  - FONDO;
  if (l < 0) l = 0;
  if (m < 0) m = 0;
  if (r < 0) r = 0;

  int suma = l + m + r;

  if (suma > MIN_LINEA) {
    // ---- Línea detectada: PID ----
    leds[0] = CRGB::Green;

    // posición: -1000 (línea a la izquierda) ... +1000 (a la derecha)
    float error = (1000.0 * (r - l)) / suma;
    ultimoError = error;

    integral += error;
    float derivada = error - errorPrev;
    errorPrev = error;

    float correccion = KP * error + KI * integral + KD * derivada;

    motores(BASE + correccion, BASE - correccion);
  } else {
    // ---- Línea perdida: giro hacia donde estaba ----
    leds[0] = CRGB::Red;
    integral = 0;
    if (ultimoError >= 0) {
      motores(BASE, -BASE);
    } else {
      motores(-BASE, BASE);
    }
  }
  FastLED.show();
}