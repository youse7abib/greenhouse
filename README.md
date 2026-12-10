# FloraByte

A 0.25 m² closed-loop smart greenhouse. Team 10229, Grade 11, semester 2, 2025-2026, STEM High School for Boys, 6th of October.

FloraByte grows a small bed of orchids and coriander inside a recycled even-span greenhouse and keeps the conditions right without anyone watching it. It reads soil moisture, air temperature and humidity, and light level, then switches a water pump, a ventilation fan, a grow light and a servo-driven shade by itself.

The project page is published at **https://youse7abib.github.io/greenhouse/**, and the full write-up is at **https://youse7abib.github.io/greenhouse/capstone.html**.

![DHT22 and LCD wiring](hardware/dht22-lcd-wiring.jpg)

## How it works

One loop runs on the microcontroller: read the sensors, compare each reading against its threshold, switch the matching actuator, redraw the LCD. The thresholds are constants at the top of the sketch, so they can be tuned without touching the logic.

| Reading | Threshold in the code | What happens |
| --- | --- | --- |
| Soil moisture, `A0` | above 950 (dry) | water pump runs until the soil is wet again |
| Air temperature, DHT22 on D6 | above 25 C | fan on |
| Air temperature | above 35 C | shade servo turns to 180 degrees |
| Light, LDR on A1 | 300 or below on the inverted reading | grow light on |

The 20x4 LCD cycles through three screens every three seconds: climate (temperature, humidity, fan, shade), soil (raw reading, level, pump) and light (raw reading, state, lamp).

The relay board is active LOW, so every relay pin is driven HIGH at boot and the pump, fan and lamp all start off.

## Hardware

| Part | Notes |
| --- | --- |
| Microcontroller | Arduino UNO compatible board. The written report describes an ESP-32 with a Wi-Fi dashboard; the sketches here are plain Arduino with 5 V logic |
| Temperature and humidity | DHT22 |
| Soil moisture | analog probe with its comparator module, on `A0` |
| Light | LDR on `A1` |
| Switching | 4 channel 5 V relay module, active LOW |
| Water | 12 V DC pump and a 12 V supply |
| Air | 12 V DC fan |
| Shade | hobby servo on D7 |
| Display | 20x4 I2C LCD at address 0x27 |
| Structure | recycled wood frame, flattened plastic bottles as glazing, even-span roof at 30 degrees, 0.6 m by 0.4 m |

Wiring notes and the full pin map are in [hardware/wiring.md](hardware/wiring.md).

## Repository layout

```
.
|-- index.html           project landing page
|-- capstone.html        the full web write-up: challenge, system, gallery, specs
|-- styles.css           styling for the landing page
|-- script.js            page interactions
|-- docs/                proposal, poster, portfolio and full report as PDF
|-- firmware/
|   |-- florabyte/       integrated sketch: every sensor and actuator together
|   |-- examples/        the four subsystem sketches we built it from
|   `-- lib/             vendored LiquidCrystal_I2C 1.1.2 (third party, see its ATTRIBUTION.md)
`-- hardware/            wiring notes and the DHT22 + LCD photo
```

The project photos and team photos sit at the top level, next to the pages that use them.

## The web report

Two pages, no build step:

- `index.html` - what the project is, how the control loop works, the hardware list, the gallery and links to the documents.
- `capstone.html` - the full write-up: the challenge and the solution, the core technologies, the prototype gallery and the technical specs.

Both are plain HTML, CSS and JavaScript, served by GitHub Pages from the root of `main`.

## Firmware

Open `firmware/florabyte/florabyte.ino` in the Arduino IDE.

- Board: Arduino UNO (or any board with the same pin names and 5 V logic).
- Libraries: `DHT sensor library` by Adafruit plus its `Adafruit Unified Sensor` dependency, installable from the Library Manager. `LiquidCrystal_I2C` is vendored in `firmware/lib`, or install version 1.1.2 from the Library Manager. `Wire` and `Servo` ship with the IDE.
- Upload, then open the serial monitor at 9600 baud to watch the readings.

`firmware/README.md` describes each sketch and the pin map.

## Results

The report logs five consecutive days of readings. Average values were 22.85 C, 57.08 percent humidity, a soil reading of 1686 and an LDR reading of 785.24, all inside the bands the plants need, with the pump, fan, shade and lamp switching on their own. The 30 degree even-span roof was modelled at 1.388 air changes per hour from the 6th of October average wind speed, and one irrigation cycle was calculated at about 0.5 L of water. All of the numbers and the reasoning behind them are in [docs/report.pdf](docs/report.pdf).

## Documents

| File | What it is |
| --- | --- |
| [docs/proposal.pdf](docs/proposal.pdf) | the capstone proposal and project design |
| [docs/poster.pdf](docs/poster.pdf) | the A4 poster |
| [docs/portfolio.pdf](docs/portfolio.pdf) | the portfolio, including the Egypt Grand Challenges research and prior solutions |
| [docs/report.pdf](docs/report.pdf) | the full report: methods, results, analysis, conclusions |

## Team

Team 10229, STEM High School for Boys, 6th of October:

- Ahmed Anwar
- Kyrillos Youssef
- Yousef Habib
- Asser Hatem

Coursework for the 2025-2026 school year. No open source license is attached.
