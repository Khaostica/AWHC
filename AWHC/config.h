#pragma once
#include <Arduino.h>

// Pins
const int humidityPin = 2;
const int buzzerPin = 4;
const int ledBluePin = 6;
const int trigPin = 7; // ultrasonic trig pin
const int echoPin = 8; // ultrasonic echo pin
const int ledRedPin = 9;
const int ledGreenPin = 10;
const int pumpRelayPin = 11;
const int humidifierRelayPin = 12;
const int soilPin = A0;

// Relay Configuration (Active-Low)
const int relayOn = LOW;
const int relayOff = HIGH;

// RGB LED Configuration (Common Anode)
const int ledOn = LOW;
const int ledOff = HIGH;

// Default Target Ranges
const int defaultSoilLow = 30; // % WBV
const int defaultSoilHigh = 45; // % WBV
const int defaultHumidityLow = 50; // % RH
const int defaultHumidityHigh = 70; // % RH

// Soil Sensor Calibration
const int soilAir = 518; // 0% WBV
const int soilWater = 222; // 100% WBV

// Reservoir
const int reservoirLowPercent = 20; // indicator threshold
const int reservoirEmptyPercent = 0;
const int ultrasonicEmpty = 865;
const int ultrasonicFull = 177;
const int levelSamples = 10; // ultrasonic readings averaged for each water level reading
const int levelSampleDelay = 60; // ms between ultrasonic readings, so old echoes die out

// Timing
const long sensorInterval = 3000; // 3 s
const long publishInterval = 900000; // 15 min
const long alertInterval = 600000; // 10 min
const long soakTime = 120000; // 2 min
const long maxPumpTime = 10000; // 10 s pump limit
const long maxRunTime = 120000; // 2 min mister limit
const long humidityCheckTime = 20000; // 20 s
const long beepTime = 500; // 0.5 s
const long reconnectInterval = 10000; // 10 s between reconnect attempts
const long refillSettleTime = 15000; // 15 s

// Fault Checks
const int minMoistureRise = 2; // % WBV counted as "moisture rose"
const int minHumidityRise = 2; // % RH counted as "humidity rose"
const int soilMargin = 50; // raw reading out-of-range limit

// Adafruit IO
const char aioServer[] = "io.adafruit.com";
const int aioPort = 8883; // MQTT over TLS
const char feedSoilMoisture[] = "soil-moisture";
const char feedHumidity[] = "humidity";
const char feedReservoirLevel[] = "reservoir-level";
const char feedSoilLow[] = "soil-low";
const char feedSoilHigh[] = "soil-high";
const char feedHumidityLow[] = "humidity-low";
const char feedHumidityHigh[] = "humidity-high";
const char feedSystemStatus[] = "system-status";
const char feedFaultReset[] = "fault-reset";

// System Status
const int statusNormal = 1;
const int statusFault = 0;