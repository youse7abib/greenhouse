# FloraByte - Smart Greenhouse System

Capstone project page for a smart greenhouse: the hardware build, the control logic, and the results, presented as a web report you can open in a browser.

## What is here

- `index.html` - the project landing page: problem, system overview, results
- `capsonte.html` - the capstone write-up: circuit design, 3D model, prototype photos, sensor data, outcomes
- `styles.css`, `script.js` - styling and page interactions

## The project

A greenhouse that manages its own climate. Sensors read temperature, humidity and soil moisture; a microcontroller drives irrigation and ventilation against target ranges; the readings and actuator states are logged so the growth cycle can be reviewed afterwards.

The page shows the circuit, the printed/assembled prototype, the sensor plots and the comparison against a manually managed bed.

## Stack

HTML, CSS and JavaScript for the report. Arduino / ESP32 firmware for the device (see the write-up page).

## Run it

Open `index.html` in a browser.

## Note

`capsonte.html` is misspelled in the filename. Renaming it to `capstone.html` (and updating the link in `index.html`) would be worth doing before this goes in front of anyone.
