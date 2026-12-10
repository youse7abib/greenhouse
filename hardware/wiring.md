# Wiring

## Pin map

| Signal | Board pin | Goes to |
| --- | --- | --- |
| DHT22 data | D6 | DHT22 data pin, with the 10k pull-up to 5 V |
| DHT22 power | 5 V and GND | DHT22 VCC and GND |
| Soil moisture | A0 | analog output of the soil sensor module |
| LDR | A1 | junction of the LDR and its fixed resistor |
| Pump relay | D2 | IN1 on the relay module |
| Fan relay | D3 | IN2 on the relay module |
| Grow light relay | D4 | IN3 on the relay module |
| Shade servo | D7 | servo signal wire |
| LCD | SDA, SCL | 20x4 I2C LCD at address 0x27 |

The relay module takes 5 V and GND from the board. Its inputs are active LOW, so a LOW signal closes the contact.

## Pump on the 12 V rail

The pump runs from its own 12 V supply and is switched on the positive side:

- Pump negative to the 12 V supply negative.
- Pump positive to the relay COM terminal.
- 12 V supply positive to the relay NO terminal.

The fan is wired the same way on its own relay channel. Join the 12 V supply negative to the board GND so the relay inputs share a reference, and keep the 12 V rail away from the board's 5 V pin.

## Grow light

The lamp in the report is a 220 V fixture on the fourth relay channel. Mains wiring has to be done and checked by someone who knows what they are doing, kept physically separated from the low voltage side, and never worked on while plugged in. If that is not possible, use a 12 V LED strip on the same channel instead.

## Photo

`dht22-lcd-wiring.jpg` shows the DHT22 and the LCD wired on the breadboard.
