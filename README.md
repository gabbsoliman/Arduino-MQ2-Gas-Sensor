# Arduino MQ2 Gas Sensor

A gas leak detector built with an Arduino Uno R3 and an MQ-2 gas sensor. It shows the air quality reading on a 16x2 I2C LCD. When the reading goes past a set threshold, a red LED and an active buzzer turn on and the LCD shows a **WARNING!** message.

## Circuit Diagram

![Circuit Diagram](hardware/circuit_diagram.png)

## Features

- Reads gas concentration from the MQ-2 sensor in real time
- Shows the Air Quality Level (AQL) on a 16x2 I2C LCD
- Flashes the LED and sounds the buzzer when gas is detected
- Shows a **WARNING!** message on the LCD during an alarm
- Prints to Serial at 9600 baud, for debugging

## Components

| Component | Quantity |
|---|---|
| Arduino Uno R3 | 1 |
| MQ-2 Gas Sensor | 1 |
| 16x2 LCD Module with I2C backpack (address `0x27`) | 1 |
| Active Buzzer | 1 |
| Red LED | 1 |
| Resistor (220Ω, for the LED) | 1 |
| Breadboard | 1 |
| Jumper wires | As needed |
| USB Type-B cable | 1 |

## Pin Connections

These pins match the sketch in [`src/sktech_nov29d/sktech_nov29d.ino`](src/sktech_nov29d/sktech_nov29d.ino).

| Component | Component Pin | Arduino Pin |
|---|---|---|
| LCD (I2C) | GND | GND |
| LCD (I2C) | VCC | 5V |
| LCD (I2C) | SDA | A4 / SDA |
| LCD (I2C) | SCL | A5 / SCL |
| MQ-2 Gas Sensor | VCC | 5V |
| MQ-2 Gas Sensor | GND | GND |
| MQ-2 Gas Sensor | Analog Out (A0) | A1 |
| Red LED | Anode (+), through the resistor | D2 |
| Red LED | Cathode (−) | GND |
| Active Buzzer | Positive (+) | D3 |
| Active Buzzer | Negative (−) | GND |

> **Note:** If your wiring matches the circuit diagram and not the table above, change the `#define` pin values at the top of the sketch to match your wiring.

## Project Structure

```
Arduino MQ2 Gas Sensor/
├── hardware/
│   └── circuit_diagram.png       # Circuit wiring diagram
├── lib/
│   ├── LiquidCrystal_I2C-1.1.2/  # I2C LCD library
│   ├── MQ2_LPG-1.0.1/            # Optional MQ-2 library (ESP32/ESP8266 only)
│   └── ZIP/                      # Zipped copies of the libraries
├── src/
│   └── sktech_nov29d/
│       └── sktech_nov29d.ino     # Main Arduino sketch
├── LICENSE                       # MIT License
└── README.md
```

## Libraries

| Library | Version | Required? | Compatible Boards | License |
|---|---|---|---|---|
| [LiquidCrystal_I2C](https://github.com/marcoschwartz/LiquidCrystal_I2C) | 1.1.2 | ✅ Yes | Arduino AVR (Uno, Nano, Mega) | No license file included (see note below) |
| [MQ2_LPG](https://github.com/cakraawijaya/MQ2_LPG) | 1.0.1 | ❌ No (optional) | ESP32, ESP8266 | MIT |

### Installing the Libraries

Only **LiquidCrystal_I2C** is needed to run this project.

1. Open the **Arduino IDE**.
2. Go to **Sketch → Include Library → Add .ZIP Library...**
3. Pick `lib/ZIP/LiquidCrystal_I2C-1.1.2.zip`.

### MQ2_LPG Library Compatibility

The main sketch does **not** use the MQ2_LPG library. It reads the MQ-2 sensor directly with `analogRead()`, so you do not need to install MQ2_LPG to build or run this project.

MQ2_LPG is included only as an optional extra for people who want calibrated PPM readings on an **ESP32** or **ESP8266** board.

| Board | Works with MQ2_LPG 1.0.1? |
|---|---|
| ESP32 | ✅ Yes (tested, compiles) |
| ESP8266 | ✅ Yes (supported by the library) |
| Arduino Uno / AVR boards | ❌ No, it does not compile |

Why it doesn't work on the Uno:

- The library uses a parameter named `ADC`, which clashes with a built-in name on AVR boards.
- The library calls `EEPROM.begin()` and `EEPROM.commit()`. Only ESP boards have these functions.

> **Note:** The library's `library.properties` says it supports all boards (`architectures=*`), but in practice it only works on ESP boards.

## How It Works

1. On startup, the Arduino turns on the LCD and its backlight, and sets the LED and buzzer pins as outputs.
2. In the main loop, it reads the analog value (0–1023) from the MQ-2 sensor.
3. It shows the value on the first row of the LCD as `AQL: <value>`.
4. If the value is **above 50**:
   - The LED and buzzer turn on for 500 ms, then off for 500 ms, so they blink and beep.
   - The second row of the LCD shows **WARNING!**
5. If the value is 50 or below, the LED and buzzer stay off and the **WARNING!** message is cleared from the LCD.

### Changing the Alarm Threshold

The alarm turns on at a raw reading above `50`. Change this number in the sketch to make the alarm more or less sensitive:

```cpp
if (ppm > 50) {
```

> **Note:** The value shown is the raw analog reading (0–1023), not a real PPM value. To get real PPM values you need to calibrate the sensor.

## Getting Started

1. Wire the circuit using the [circuit diagram](#circuit-diagram) and the [pin connections](#pin-connections) table.
2. Install the libraries (see [Installing the Libraries](#installing-the-libraries)).
3. Open `src/sktech_nov29d/sktech_nov29d.ino` in the Arduino IDE.
4. Go to **Tools → Board → Arduino Uno**, then pick the right port.
5. Click **Upload**.
6. Let the MQ-2 sensor warm up for a few minutes so its readings settle.

## Troubleshooting

| Problem | Fix |
|---|---|
| LCD is on but shows no text | Turn the contrast screw on the I2C backpack. |
| LCD shows nothing at all | Check the I2C address. Some modules use `0x3F` instead of `0x27`. Run an I2C scanner sketch to find it. |
| Alarm keeps going off | Let the sensor warm up, or raise the threshold value. |
| Readings stay at 0 | Check the sensor's analog output wire and its power wires. |

## Credits

This project bundles third-party libraries. Each one belongs to its original authors and keeps its own license. The MIT License for this project does **not** apply to them.

- **LiquidCrystal_I2C 1.1.2**: by Frank de Brabander, maintained by Marco Schwartz, based on work by DFRobot. Source: <https://github.com/marcoschwartz/LiquidCrystal_I2C>. The bundled copy has no license file. It is included here unchanged, for convenience. You can also install it from the Arduino IDE Library Manager.
- **MQ2_LPG 1.0.1**: by Devan C. M. Wijaya. Source: <https://github.com/cakraawijaya/MQ2_LPG>. Licensed under the MIT License (see `lib/MQ2_LPG-1.0.1/LICENSE`).

## License

This project's own code and files (the sketch, circuit diagram and docs) are released under the [MIT License](LICENSE). The bundled libraries in `lib/` keep their original licenses, as listed in [Credits](#credits).

## Safety Notice

This project is for learning only. Do **not** use it in place of a certified gas detector or safety device.
