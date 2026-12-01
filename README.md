# Automatic Watering and Humidity Controller (AWHC)

This repo holds the firmware for the AWHC prototype built by Team 18 in ELEC 290. The controller keeps the soil moisture and humidity of a single houseplant within set ranges, and sends live readings to an Adafruit IO web dashboard. From the dashboard, the user can change the default ranges and see when the water reservoir is low or a system fault has occurred.


## Hardware

| Part | Model |
| --- | --- |
| MCU | Arduino UNO WiFi Rev2 |
| Adapter | Dual-Port 5 V USB Wall Adapter (Port 1: Pump + Mister through the relay contacts, Port 2: Arduino) |
| Relay | 2-Channel 5 V Relay Module |
| Humidity sensor | DHT11 Temperature and Humidity Sensor |
| Ultrasonic sensor | HC-SR04 Ultrasonic Distance Sensor |
| Soil sensor | Capacitive Soil Moisture Sensor v1.2 |
| RGB LED | 5 mm Common-Anode RGB LED |
| Buzzer | Active Piezo Buzzer |
| Humidifier | Micro-USB Ultrasonic Mist Maker Module |
| Pump | 3-6 V DC Micro Submersible Water Pump |


## Pin Map

| Pin | Connection |
| --- | --- |
| D2 | Humidity sensor DATA |
| D4 | Buzzer + |
| D6 | RGB LED B |
| D7 | Ultrasonic sensor Trig |
| D8 | Ultrasonic sensor Echo |
| D9 | RGB LED R |
| D10 | RGB LED G |
| D11 | Relay IN1 (pump) |
| D12 | Relay IN2 (humidifier) |
| A0 | Soil moisture sensor AOUT |

`AWHC/config.h` is the only file where pin numbers are assigned to variables. Changes to the pin layout require updating both `AWHC/config.h` and the AWHC schematic.


## Setup

1. Install the **Arduino megaAVR Boards** package.

2. Install these libraries:

   | Library | Author | Used for |
   | --- | --- | --- |
   | WiFiNINA | Arduino | Wi-Fi and TLS connection |
   | ArduinoMqttClient | Arduino | MQTT messages to Adafruit IO |
   | DHT sensor library | Adafruit | Humidity sensor |
   | Adafruit Unified Sensor | Adafruit | Required by the DHT library |

3. Copy `AWHC/arduino_secrets.example.h` to `AWHC/arduino_secrets.h` and fill in your Wi-Fi and Adafruit IO details. For a WPA2-Enterprise network such as QueensU-Secure, set `SECRET_SSID` to `"QueensU-Secure"`, `SECRET_PASS` to your netID password, and uncomment `SECRET_USERNAME` with your netID. Sketches in `tests/` that use Wi-Fi need their own copy in their folder. `arduino_secrets.h` is gitignored, so never commit it. If a key is ever committed, regenerate it in Adafruit IO.

4. Open `AWHC/AWHC.ino`, select the UNO WiFi Rev2, and upload.

5. To see Serial Monitor output, keep `troubleshooting = true` in `AWHC/troubleshooting.h` and open the Serial Monitor at 9600 baud. `showMoisture`, `showMoistureRaw`, `showHumidity`, `showLevel`, `showControlStates`, and `showNetwork` in the same file pick what gets printed (e.g. only `showNetwork` while testing the connection). `disablePump` and `disableMister` keep the pump or mister off (e.g. while testing the connection). For the final build, set `troubleshooting`, `disablePump`, and `disableMister` to `false`.


## Repository Layout

- `AWHC/` – main firmware: `sensing`, `control`, `alerts`, `comms`, `settings`, `troubleshooting`, plus `config.h`
- `tests/` – individual sketches for calibrating/testing parts
- `docs/` – dashboard feeds, calibration values, diagrams, and test results


## Workflow

- Run `git pull` on `main` before starting a new branch.
- Make changes on your own branch, never directly on `main`.
- Commit with a short description of the change.
- Merge through a pull request, after checking its **Files changed** tab for any `arduino_secrets.h` or real keys.
- Post calibration values and wiring changes in Teams, and record them in `docs/`.