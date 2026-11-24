#include "config.h"
#include "sensing.h"
#include "settings.h"

long lastSensorRead = 0;

void setup()
{
  // relays off before the pins become outputs to prevent pump/humidifier from starting at power-up
  digitalWrite (pumpRelayPin, relayOff);
  digitalWrite (humidifierRelayPin, relayOff);

  pinMode (pumpRelayPin, OUTPUT);
  pinMode (humidifierRelayPin, OUTPUT);

  Serial.begin (9600);
  setupSensors();
  loadTargets();
}

void loop()
{
  long duration = millis() - lastSensorRead; // duration since last reading; millis is a "stopwatch"

  if (duration >= sensorInterval)
  {
    lastSensorRead = millis(); // duration restarts from 0 on the next loop

    float moisture = readMoisture();
    float humidity = readHumidity();
    float level = readLevel();

    Serial.print ("Moisture: ");
    Serial.print (moisture);
    Serial.print (" % WBV | Humidity: ");
    Serial.print (humidity);
    Serial.print (" % RH | Reservoir: ");
    Serial.print (level);
    Serial.println (" %");
  }
}