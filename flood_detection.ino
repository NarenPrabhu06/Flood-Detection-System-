#include <WiFi.h>
#include <HTTPClient.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

// WiFi Credentials
const char* ssid = "NP";
const char* password = "np61282006";

// ThingSpeak
String apiKey = "WZXT2YES5R6F16HE";
const char* server = "http://api.thingspeak.com/update";

// Pins
#define FLOAT1 27
#define FLOAT2 26
#define TRIG 5
#define ECHO 18
#define BUZZER 23

long duration;
float distance;

int level = 0;
String alertStage = "SAFE";

void setup() {

  Serial.begin(115200);

  pinMode(FLOAT1, INPUT_PULLUP);
  pinMode(FLOAT2, INPUT_PULLUP);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(BUZZER, OUTPUT);

  lcd.init();
  lcd.backlight();

  WiFi.begin(ssid, password);
  lcd.print("Connecting WiFi");
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }

  lcd.clear();
  lcd.print("WiFi Connected");
  delay(2000);
  lcd.clear();
}

void loop() {

  // Ultrasonic
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  duration = pulseIn(ECHO, HIGH);
  distance = duration * 0.034 / 2;

  int float1State = digitalRead(FLOAT1);
  int float2State = digitalRead(FLOAT2);

  // Level Logic
  if (float2State == LOW) {
    level = 3;
    alertStage = "DANGER";
  }
  else if (float1State == LOW) {
    level = 2;
    alertStage = "WARNING";
  }
  else if (distance < 20) {
    level = 1;
    alertStage = "LOW LEVEL";
  }
  else {
    level = 0;
    alertStage = "SAFE";
  }

  // Buzzer Control
  if (level >= 2) {
    digitalWrite(BUZZER, HIGH);
  } else {
    digitalWrite(BUZZER, LOW);
  }

  // LCD Display
  lcd.setCursor(0,0);
  lcd.print("Dist:");
  lcd.print(distance);
  lcd.print(" cm ");

  lcd.setCursor(0,1);
  lcd.print("Lvl:");
  lcd.print(level);
  lcd.print(" ");
  lcd.print(alertStage);

  // Send to ThingSpeak
  if(WiFi.status()== WL_CONNECTED){
    HTTPClient http;
    String url = server;
    url += "?api_key=" + apiKey;
    url += "&field1=" + String(distance);
    url += "&field2=" + String(level);
    url += "&field3=" + alertStage;

    http.begin(url);
    http.GET();
    http.end();
  }

  delay(15000); // ThingSpeak limit
}
