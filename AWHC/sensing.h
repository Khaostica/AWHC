#pragma once

void setupSensors();
float readMoisture(); // % WBV

extern int soilRaw; // last raw soil sensor reading (0-1023), kept for troubleshooting
float readHumidity(); // % RH
float readLevel(); // % capacity (water reservoir)