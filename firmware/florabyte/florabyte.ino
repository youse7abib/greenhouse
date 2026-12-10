// FloraByte - closed-loop smart greenhouse
// Team 10229, STEM High School for Boys, 6th of October
// Ahmed Anwar, Kyrillos Youssef, Yousef Habib, Asser Hatem
//
// Reads soil moisture, air temperature and humidity, and light level,
// then drives a water pump, a fan, a grow light and a shade servo.
// The relay module is active LOW: HIGH means the device is off.

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>
#include <Servo.h>

// LCD
LiquidCrystal_I2C lcd(0x27, 20, 4);

// DHT22
#define DhtPin 6
#define DHTType DHT22
DHT dht(DhtPin, DHTType);

// Pins
const int soilPin = A0;
const int ldrPin  = A1;   // kept off A0 so it does not clash with the soil sensor
const int pumpRelay = 2;
const int fanRelay  = 3;
const int lightRelay = 4;
const int servoPin = 7;

// Servo
Servo myServo;

// Thresholds
const float fanTemp = 25;
const float servoTemp = 35;

// Page system
int page = 0;
unsigned long lastPageChange = 0;

void setup() {
  Serial.begin(9600);

  dht.begin();

  lcd.init();
  lcd.backlight();

  pinMode(pumpRelay, OUTPUT);
  pinMode(fanRelay, OUTPUT);
  pinMode(lightRelay, OUTPUT);

  digitalWrite(pumpRelay, HIGH);
  digitalWrite(fanRelay, HIGH);
  digitalWrite(lightRelay, LOW);

  myServo.attach(servoPin);
  myServo.write(0);

  lcd.setCursor(0,0);
  lcd.print("FloraByte");
  delay(2000);
  lcd.clear();
}

void loop() {

  // ===== READ SENSORS =====
  int soil = analogRead(soilPin);
  int ldr  = 1023 - analogRead(ldrPin);

  float t = dht.readTemperature();
  float h = dht.readHumidity();

  // ===== SOIL =====
  String soilState;
  if (soil < 300) soilState = "HIGH";
  else if (soil <= 950) soilState = "MID ";
  else soilState = "LOW ";

  if (soil > 950) digitalWrite(pumpRelay, LOW);
  else digitalWrite(pumpRelay, HIGH);

  // ===== FAN =====
  if (t > fanTemp) digitalWrite(fanRelay, LOW);
  else digitalWrite(fanRelay, HIGH);

  // ===== SERVO =====
  if (t > servoTemp) myServo.write(180);
  else myServo.write(0);

  // ===== LDR =====
  String lightState;
  if (ldr <= 300) {
    digitalWrite(lightRelay, HIGH);
    lightState = "DARK";
  } else {
    digitalWrite(lightRelay, LOW);
    lightState = "BRIGHT";
  }

  // ===== PAGE SWITCH (every 3 sec) =====
  if (millis() - lastPageChange > 3000) {
    page++;
    if (page > 2) page = 0;
    lcd.clear();
    lastPageChange = millis();
  }

  // ===== DISPLAY =====
  if (page == 0) {
    lcd.setCursor(0,0);
    lcd.print("Temp: "); lcd.print(t); lcd.print("C   ");
    lcd.setCursor(0,1);
    lcd.print("Hum: "); lcd.print(h); lcd.print("%   ");
    lcd.setCursor(0,2);
    lcd.print("Fan: ");
    lcd.print(t > fanTemp ? "ON " : "OFF");
    lcd.setCursor(0,3);
    lcd.print("Servo: ");
    lcd.print(t > servoTemp ? "UP " : "DOWN");
  }

  else if (page == 1) {
    lcd.setCursor(0,0);
    lcd.print("Soil: "); lcd.print(soil);
    lcd.setCursor(0,1);
    lcd.print("Level: "); lcd.print(soilState);
    lcd.setCursor(0,2);
    lcd.print("Pump: ");
    lcd.print(soil > 950 ? "ON " : "OFF");
  }

  else if (page == 2) {
    lcd.setCursor(0,0);
    lcd.print("Light: "); lcd.print(ldr);
    lcd.setCursor(0,1);
    lcd.print("State: "); lcd.print(lightState);
    lcd.setCursor(0,2);
    lcd.print("LED: ");
    lcd.print(ldr <= 300 ? "ON " : "OFF");
  }

}
