#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27,20,4);

const int LedRelayPin = 7; 
const int ldrPin = A1; 

void setup() {
  Serial.begin(9600);

  pinMode(LedRelayPin, OUTPUT);
  pinMode(ldrPin, INPUT);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0,0);
  lcd.print("LDR System");
  delay(2000);
  lcd.clear();
}

void loop() {

  int ldrStatus = 1023- analogRead(ldrPin);

  // Print to Serial
  Serial.print("LDR Value: ");
  Serial.println(ldrStatus);

  // Display value on LCD
  lcd.setCursor(0,0);
  lcd.print("LDR: ");
  lcd.print(ldrStatus);
  lcd.print("     "); // clear old digits

  // Control LED + Display state
  lcd.setCursor(0,1);
  if (ldrStatus <= 300) {
    digitalWrite(LedRelayPin, HIGH);
    lcd.print("Light: DARK    ");
  } else {
    digitalWrite(LedRelayPin, LOW);
    lcd.print("Light: BRIGHT  ");
  }

  delay(500);
}
