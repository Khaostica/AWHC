#include "troubleshooting.h"
#include "sensing.h"
#include <Arduino.h>

bool countdownLineOpen = false; // a countdown number was printed without a newline yet

// ends an open countdown line so other messages start on their own line
void closeCountdownLine()
{
  if (countdownLineOpen)
    Serial.println();
  countdownLineOpen = false;
}

void setupTroubleshooting()
{
  if (!troubleshooting)
    return;

  Serial.begin (9600);

  if (!showControlStates)
    return;

  if (disablePump)
    Serial.println ("Pump disabled (troubleshooting.h)");
  if (disableMister)
    Serial.println ("Mister disabled (troubleshooting.h)");
}

void printReadings (float moisture, float humidity, float level)
{
  if (!troubleshooting || (!showMoisture && !showHumidity && !showLevel))
    return;

  closeCountdownLine();

  bool first = true; // " | " goes between readings, not before the first one

  if (showMoisture)
  {
    Serial.print ("Moisture: ");
    Serial.print (moisture);
    Serial.print (" % WBV");
    if (showMoistureRaw)
    {
      Serial.print (" (raw ");
      Serial.print (soilRaw);
      Serial.print (")");
    }
    first = false;
  }

  if (showHumidity)
  {
    if (!first)
      Serial.print (" | ");
    Serial.print ("Humidity: ");
    Serial.print (humidity);
    Serial.print (" % RH");
    first = false;
  }

  if (showLevel)
  {
    if (!first)
      Serial.print (" | ");
    Serial.print ("Reservoir: ");
    Serial.print (level);
    Serial.print (" %");
  }

  Serial.println();
}

void printControlState (const char message[])
{
  if (!troubleshooting || !showControlStates)
    return;

  closeCountdownLine();
  Serial.println (message);
}

void printControlState (const char message[], const char detail[])
{
  if (!troubleshooting || !showControlStates)
    return;

  closeCountdownLine();
  Serial.print (message);
  Serial.println (detail);
}

void printNetwork (const char message[])
{
  if (!troubleshooting || !showNetwork)
    return;

  closeCountdownLine();
  Serial.println (message);
}

void printCountdown (int seconds, bool first)
{
  if (!troubleshooting || !showNetwork)
    return;

  if (!first && countdownLineOpen)
    Serial.print (", "); // no comma when the countdown continues on a new line after another message
  Serial.print (seconds);
  countdownLineOpen = true;
}

void endCountdown()
{
  if (!troubleshooting || !showNetwork)
    return;

  closeCountdownLine();
}
