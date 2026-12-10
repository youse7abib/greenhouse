#include <Wire.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27,20,4);

#include <DHT.h> //Include the DHT library.

#define DhtPin 6 //Define the type data pin
#define DHTType DHT22 //Define the DHT sensor (DHT11, DHT21, or DHT22)

//Instantiate the dht class with our data pin and DHT type.
DHT dht = DHT(DhtPin, DHTType);


int FanRelayPin = 3;

void setup() {
  Serial.begin(9600); //Start the serial interface on 9600
    dht.begin();   //Call the begin class in the dht object

  lcd.init();
  lcd.backlight();

  pinMode(FanRelayPin, OUTPUT);
  digitalWrite(FanRelayPin, HIGH);

  lcd.setCursor(0,0);
  lcd.print("Humidity & Temp");
}

void loop() {
  delay(2000); // Delay for 2 seconds as the DHT22 sampling rate is 0.5Hz
  
  float h = dht.readHumidity(); //read the humidity from the sensor
  
  float t = dht.readTemperature();  // Read temperature as Celsius (the default), insert true as a parameter for fahrenheit

  // Check for any errors, if there is, display error and restart.
  if (isnan(h) || isnan(t)) {
    Serial.println("Failed to read from the DHT sensor, check wiring.");
    return;
  }
  
  //Print out the humidity
  Serial.print("Humidity: ");
  Serial.print(h);
  
  //Print out the Temperature
  Serial.print("% || Temperature: ");
  Serial.print(t);
  Serial.print("°C ");
  
  //Print new line
  Serial.println();


       lcd.setCursor(0,0);
       lcd.print("Humidity:");
       lcd.setCursor(9,0);
       lcd.print(h);
       lcd.setCursor(15,0);
       lcd.print("%");
       lcd.setCursor(0,1);
       lcd.print("Temp:");
       lcd.setCursor(9,1);
       lcd.print(t);
       lcd.setCursor(15,1);
       lcd.print("C ");

    // Fan control based on temperature
  lcd.setCursor(0,2);
  if (t > 25) {
    digitalWrite(FanRelayPin, LOW);  // Turn fan ON
    lcd.print("Fan: ON        ");
  } else {
    digitalWrite(FanRelayPin, HIGH); // Turn fan OFF
    lcd.print("Fan: OFF       ");
  }
}
