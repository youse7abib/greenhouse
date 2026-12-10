# Firmware

## Sketches

| Sketch | What it is |
| --- | --- |
| `florabyte/florabyte.ino` | the integrated program: DHT22, soil moisture, LDR, LCD, pump, fan, grow light and shade servo in one loop |
| `examples/soil_moisture/` | soil reading and the pump relay on its own |
| `examples/dht22_display/` | temperature and humidity on the LCD, with the fan relay |
| `examples/fan_and_shade/` | fan and servo from the temperature reading |
| `examples/light_control/` | LDR reading and the light relay |

The four sketches in `examples/` are the steps the integrated program was built from. They were written at different times, so their pin choices differ slightly: `light_control` drives the light relay from D7, while the integrated sketch moved the light to D4 and gave D7 to the servo.

## Pin map, integrated sketch

| Signal | Pin |
| --- | --- |
| DHT22 data | D6 |
| Soil moisture analog | A0 |
| LDR analog | A1 |
| Pump relay | D2 |
| Fan relay | D3 |
| Grow light relay | D4 |
| Shade servo | D7 |
| LCD I2C | SDA and SCL (A4 and A5 on an UNO) |

## Libraries

- `DHT sensor library` by Adafruit, with `Adafruit Unified Sensor`. Install both from the Arduino Library Manager.
- `LiquidCrystal_I2C` 1.1.2, vendored in `lib/`. Copy that folder into your Arduino `libraries` directory, or install the same version from the Library Manager.
- `Wire` and `Servo` come with the Arduino IDE.

## Notes

- The relay module is active LOW. The sketch writes HIGH to every relay pin in `setup()` so nothing switches on at power up.
- The LCD is assumed at address 0x27. Run an I2C scanner if yours differs.
- The integrated sketch reads the DHT22 on every pass of the loop. The sensor wants about two seconds between reads, so if the readings come back as NaN, add a delay at the top of `loop()`.
