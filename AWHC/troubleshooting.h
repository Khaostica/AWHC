#pragma once

// true: prints to the Serial Monitor (testing with a computer), based on the switches below
// false: prints nothing (final build, e.g. running from the wall adapter)
const bool troubleshooting = true;

// what gets printed while troubleshooting is true
const bool showMoisture = true; // soil moisture every reading
const bool showMoistureRaw = false; // raw soil sensor reading (0-1023) beside the soil moisture
const bool showHumidity = true; // humidity every reading
const bool showLevel = true; // reservoir level every reading
const bool showControlStates = false; // Watering, Soaking, Humidifying, faults, pump/mister disabled, etc.
const bool showNetwork = true; // Wi-Fi and Adafruit IO connection messages, dashboard changes

// true: the pump/mister stays off and its control is skipped (e.g. while testing network connections)
// these work even when troubleshooting is false, so set both to false for the final build
const bool disablePump = false;
const bool disableMister = false;

void setupTroubleshooting(); // starts the Serial Monitor connection, only if troubleshooting is true
void printReadings (float moisture, float humidity, float level); // one line with the readings turned on above
void printControlState (const char message[]); // e.g. "Watering"
void printControlState (const char message[], const char detail[]); // two parts, e.g. "Fault: " + reason
void printNetwork (const char message[]); // e.g. "Wi-Fi connected"
void printCountdown (int seconds, bool first); // seconds until the next reconnect attempt, on one line: "10, 9, 8"
void endCountdown(); // ends the countdown line
