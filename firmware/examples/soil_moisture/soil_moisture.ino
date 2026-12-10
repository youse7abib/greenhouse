#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 20, 4);

const int soilPin = A0;
const int relayPin = 2;

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  pinMode(relayPin, OUTPUT);
  digitalWrite(relayPin, HIGH);

  lcd.setCursor(0, 0);
  lcd.print("IRRIGATION SYSTEM");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");
  delay(2000);
  lcd.clear();
}

void loop() {
  int soilValue = analogRead(soilPin);
  Serial.println(soilValue);

  String moistureLevel;
  if (soilValue < 300) {
    moistureLevel = "HIGH";
  } else if (soilValue >= 300 && soilValue <= 950) {
    moistureLevel = "MID ";
  } else {
    moistureLevel = "LOW ";
  }

  // Display soil value + level
  lcd.setCursor(0, 0);
  lcd.print("Soil: ");
  lcd.print(soilValue);
  lcd.print(" ");          
  lcd.print(moistureLevel);

  // Control water pump
  lcd.setCursor(0, 1);
  if (soilValue > 950) {
    digitalWrite(relayPin, LOW);
    lcd.print("Pump: ON       ");
  } else {
    digitalWrite(relayPin, HIGH);
    lcd.print("Pump: OFF      ");
  }

  delay(500); 
}
