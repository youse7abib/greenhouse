#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>
#include <Servo.h>

// LCD setup
LiquidCrystal_I2C lcd(0x27, 20, 4);

// DHT22 setup
#define dataPin 6
#define DHTType DHT22
DHT dht(dataPin, DHTType);

// Fan relay pin
const int FanRelayPin = 3;

// Servo setup
Servo myServo;
const int servoPin = 7;

// Temperature thresholds
const float fanTempThreshold = 25.0;   // Fan ON above this temp
const float servoTempThreshold = 35.0; // Servo moves above this temp

void setup() {
  Serial.begin(9600);

  // DHT22 init
  dht.begin();

  // LCD init
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0,0);
  lcd.print("Temp & Fan + Servo");

  // Relay pin
  pinMode(FanRelayPin, OUTPUT);
  digitalWrite(FanRelayPin, HIGH); // Fan OFF initially

  // Servo init
  myServo.attach(servoPin);
  myServo.write(0); // start position (down)
  delay(1000);
  lcd.clear();
}

void loop() {
  delay(1000); // DHT22 sampling rate

  // Read sensor
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  // Check errors
  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("Failed to read DHT sensor!");
    lcd.setCursor(0,0);
    lcd.print("Sensor Error      ");
    return;
  }

  // Print to Serial
  Serial.print("Temp: "); Serial.print(temperature);
  Serial.print(" C | Humidity: "); Serial.println(humidity);

  // Display on LCD
  lcd.setCursor(0,0);
  lcd.print("Temp: "); lcd.print(temperature); lcd.print(" C   ");
  lcd.setCursor(0,1);
  lcd.print("Humidity: "); lcd.print(humidity); lcd.print("%   ");

  // Control fan based on temperature
  lcd.setCursor(0,2);
  if (temperature > fanTempThreshold) {
    digitalWrite(FanRelayPin, LOW); // Fan ON
    lcd.print("Fan: ON  ");
  } else {
    digitalWrite(FanRelayPin, HIGH); // Fan OFF
    lcd.print("Fan: OFF ");
  }

  // Control servo based on higher temperature threshold
  lcd.setCursor(0,3);
  if (temperature > servoTempThreshold) {
    myServo.write(180); // move servo up
    lcd.print("Servo: UP    ");
  } else {
    myServo.write(0);  // move servo down
    lcd.print("Servo: DOWN  ");
  }
}
