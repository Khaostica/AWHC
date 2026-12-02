#include "sensing.h"
#include "config.h"
#include <DHT.h>

DHT dht (humidityPin, DHT11);

void setupSensors()
{
  pinMode (trigPin, OUTPUT);
  pinMode (echoPin, INPUT);
  dht.begin();
}

// sensor reading to % capacity converter
float toPercent (long reading, long zeroValue, long fullValue)
{
  float percent = (float)(zeroValue - reading) / (zeroValue - fullValue) * 100;
  if (percent < 0)
    percent = 0;

  if (percent > 100)
    percent = 100;

  return percent;
}

// if any of the following 3 functions returns -1, it is considered a sensor error
float readMoisture()
{
  int raw = analogRead (soilPin);
  if (raw > soilAir + soilMargin)
    return -1; // reading above the max value (air value) by more than margin

  if (raw < soilWater - soilMargin)
    return -1; // reading below the min value (water value) by more than margin

  return toPercent (raw, soilAir, soilWater);
}

float readHumidity()
{
  float humidity = dht.readHumidity();

  if (humidity >= 0 && humidity <= 100)
    return humidity;

  return -1; // no valid reading
}

// one ultrasonic echo time in microseconds, 0 if no echo
long readEchoTime()
{
  digitalWrite (trigPin, LOW);
  delayMicroseconds (2);

  digitalWrite (trigPin, HIGH);
  delayMicroseconds (10);

  digitalWrite (trigPin, LOW);
  return pulseIn (echoPin, HIGH, 30000); // gives up after 30 ms
}

float readLevel()
{
  long total = 0;
  int validSamples = 0;

  for (int i = 0; i < levelSamples; i++) // averages levelSamples (10) readings
  {
    long echoTime = readEchoTime();
    if (echoTime > 0) // readings with no echo are skipped
    {
      total += echoTime;
      validSamples++;
    }
    delay (levelSampleDelay);
  }

  if (validSamples == 0)
    return -1; // no echo on any reading

  return toPercent (total / validSamples, ultrasonicEmpty, ultrasonicFull);
}