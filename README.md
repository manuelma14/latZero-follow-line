# latZero-follow-line
```
/*|----------------------------------------------------------|*/
/*|Connection sketch to eduroam network (WPA/WPA2) Enteprise |*/
/*|Suitable for almost any ESP32 microcontroller with WiFi   |*/
/*|Raspberry or Arduino WiFi CAN'T USE THIS LIBRARY!!!       |*/
/*|Edited by: Martin Chlebovec (martinius96)                 |*/
/*|Compilation under 2.0.3 Arduino Core and higher worked    |*/
/*|Compilation can be done only using STABLE releases        |*/
/*|Dev releases WILL NOT WORK. (Check your Ard. Core .json)  |*/
/*|WiFi.begin() have more parameters for PEAP connection     |*/
/*|----------------------------------------------------------|*/


#include <WiFi.h> //Wifi library
#include <Adafruit_MQTT.h>
#include <Adafruit_MQTT_Client.h>

// Recommendation. The following information is sensitive. Better
// if you save those variables in a different header file and make sure that
// new file is not pushed at any github public repository
#define EAP_ANONYMOUS_IDENTITY "20220719anonymous@urjc.es" // leave as it is
#define EAP_IDENTITY "m.martineza.2024@alumnos.urjc.es"    // Use your URJC email
#define EAP_PASSWORD ""            // User your URJC password
#define EAP_USERNAME "m.martineza.2024@alumnos.urjc.es"    // Use your URJC email

//SSID NAME
const char* ssid = "eduroam"; // eduroam SSID

WiFiClient espClient;
Adafruit_MQTT_Client mqtt(&espClient, "193.147.79.117", 21883);
Adafruit_MQTT_Publish pub(&mqtt, "/SETR/2026/4/");

void publicarStartLap() {
  mqtt.connect();
  pub.publish("{\"team_name\": \"latZero\", \"id\": \"4\", \"action\": \"START_LAP\"}");
}


void setup() {
  Serial.begin(115200);
  delay(10);
  Serial.print(F("Connecting to network: "));
  Serial.println(ssid);
  WiFi.disconnect(true); 

  WiFi.begin(ssid, WPA2_AUTH_PEAP, EAP_IDENTITY, EAP_USERNAME, EAP_PASSWORD); 

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(F("."));
  }
  Serial.println("");
  Serial.println(F("WiFi is connected!"));
  Serial.println(F("IP address set: "));
  Serial.println(WiFi.localIP()); //print LAN IP
  publicarStartLap();
}

void loop() {
  yield();
}
```

```
#include "FastLED.h"
#define PIN_RBGLED 4
#define NUM_LEDS 1
CRGB leds[NUM_LEDS];

#define TRIG_PIN 13  
#define ECHO_PIN 12  
#define PIN_ITR20001_LEFT   A2
#define PIN_ITR20001_MIDDLE A1
#define PIN_ITR20001_RIGHT  A0

// Enable/Disable motor control.
//  HIGH: motor control enabled
//  LOW: motor control disabled
#define PIN_Motor_STBY 3

// Group A Motors (Right Side)
// PIN_Motor_AIN_1: Digital output. HIGH: Forward, LOW: Backward
#define PIN_Motor_AIN_1 7
// PIN_Motor_PWMA: Analog output [0-255]. It provides speed.
#define PIN_Motor_PWMA 5

// Group B Motors (Left Side)
// PIN_Motor_BIN_1: Digital output. HIGH: Forward, LOW: Backward
#define PIN_Motor_BIN_1 8
// PIN_Motor_PWMB: Analog output [0-255]. It provides speed.
#define PIN_Motor_PWMB 6

float distancia;
const float V_SOUND_AIR = 0.0343f; // cm/us
int i = 50;

float medir(){
  digitalWrite(TRIG_PIN, HIGH); 
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW); 
  long duracion = pulseIn(ECHO_PIN, HIGH);
  distancia = duracion * V_SOUND_AIR / 2.0f;
  return distancia;
}

uint32_t Color(uint8_t r, uint8_t g, uint8_t b)
{
  return (((uint32_t)r << 16) | ((uint32_t)g << 8) | b);
}

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  digitalWrite(TRIG_PIN, LOW);
  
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
  if (i >= 255){
    i = 255;
  }
  medir();
  
  Serial.print("Distancia: ");
  Serial.print(distancia);
  Serial.println(" cm");

  int leftVal   = analogRead(PIN_ITR20001_LEFT);
  int middleVal = analogRead(PIN_ITR20001_MIDDLE);
  int rightVal  = analogRead(PIN_ITR20001_RIGHT);

  Serial.print("Left: ");
  Serial.print(leftVal);
  Serial.print(" | Middle: ");
  Serial.print(middleVal);
  Serial.print(" | Right: ");
  Serial.println(rightVal);
  
  // analogWrite(PIN_Motor_PWMA, i);
  // analogWrite(PIN_Motor_PWMB, i);
  if(middleVal < 700){
    FastLED.showColor(Color(255, 0, 0));
  }
  else {
    FastLED.showColor(Color(0, 255, 0));
  }
  delay(1000); 
  
  i = i + 20;
}
```


```
#include "FastLED.h"
#define PIN_RBGLED 4
#define NUM_LEDS 1
CRGB leds[NUM_LEDS];

#define TRIG_PIN 13  
#define ECHO_PIN 12  
#define PIN_ITR20001_LEFT   A2
#define PIN_ITR20001_MIDDLE A1
#define PIN_ITR20001_RIGHT  A0

// Enable/Disable motor control.
//  HIGH: motor control enabled
//  LOW: motor control disabled
#define PIN_Motor_STBY 3

// Group A Motors (Right Side)
// PIN_Motor_AIN_1: Digital output. HIGH: Forward, LOW: Backward
#define PIN_Motor_AIN_1 7
// PIN_Motor_PWMA: Analog output [0-255]. It provides speed.
#define PIN_Motor_PWMA 5

// Group B Motors (Left Side)
// PIN_Motor_BIN_1: Digital output. HIGH: Forward, LOW: Backward
#define PIN_Motor_BIN_1 8
// PIN_Motor_PWMB: Analog output [0-255]. It provides speed.
#define PIN_Motor_PWMB 6

const int UMBRAL = 700;
const int VEL = 100;
const int GIRO = 120;
int ultimo = 0;

float distancia;
const float V_SOUND_AIR = 0.0343f; // cm/us

float medir(){
  digitalWrite(TRIG_PIN, HIGH); 
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW); 
  long duracion = pulseIn(ECHO_PIN, HIGH);
  distancia = duracion * V_SOUND_AIR / 2.0f;
  return distancia;
}

uint32_t Color(uint8_t r, uint8_t g, uint8_t b)
{
  return (((uint32_t)r << 16) | ((uint32_t)g << 8) | b);
}

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  digitalWrite(TRIG_PIN, LOW);
  
  pinMode(PIN_Motor_STBY, OUTPUT);
  pinMode(PIN_Motor_AIN_1, OUTPUT);
  pinMode(PIN_Motor_PWMA, OUTPUT);
  pinMode(PIN_Motor_BIN_1, OUTPUT);
  pinMode(PIN_Motor_PWMB, OUTPUT);
  digitalWrite(PIN_Motor_STBY, HIGH);

  FastLED.addLeds<NEOPIXEL, PIN_RBGLED>(leds, NUM_LEDS);
  FastLED.setBrightness(20);
}

void motores(int izq, int der) {
  digitalWrite(PIN_Motor_BIN_1, izq >= 0 ? HIGH : LOW);
  analogWrite(PIN_Motor_PWMB, constrain(abs(izq), 0, 255));
  digitalWrite(PIN_Motor_AIN_1, der >= 0 ? HIGH : LOW);
  analogWrite(PIN_Motor_PWMA, constrain(abs(der), 0, 255));
}

void loop() {
  bool L = analogRead(PIN_ITR20001_LEFT)   > UMBRAL;
  bool M = analogRead(PIN_ITR20001_MIDDLE) > UMBRAL;
  bool R = analogRead(PIN_ITR20001_RIGHT)  > UMBRAL;

  if (M && !L && !R) { 
    motores(VEL, VEL);     
    FastLED.showColor(Color(0, 255, 0));
  }
  else if (L) { 
    motores(-GIRO, GIRO); 
    ultimo = -1; 
    FastLED.showColor(Color(0, 255, 0));
  }
  else if (R) { 
    motores(GIRO, -GIRO);  
    ultimo = 1;  
    FastLED.showColor(Color(0, 255, 0));
  }
  else { 
    motores(ultimo * GIRO, -ultimo * GIRO); 
    FastLED.showColor(Color(255, 0, 0)); 
  }

  FastLED.show();
}
```
