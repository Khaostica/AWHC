#include "alerts.h"
#include "config.h"
#include "control.h"

bool alertActive = false; // used to separate 1st alert from subsequent alerts
long lastAlert = 0;

void setupAlerts()
{
  // LEDs off straight after the pins become outputs (outputs start LOW, which is on for a common anode LED)
  // on this board, digitalWrite before pinMode only sets a pull-up, so it can't be done first
  pinMode (ledRedPin, OUTPUT);
  digitalWrite (ledRedPin, ledOff);
  pinMode (ledGreenPin, OUTPUT);
  digitalWrite (ledGreenPin, ledOff);
  pinMode (ledBluePin, OUTPUT);
  digitalWrite (ledBluePin, ledOff);
  pinMode (buzzerPin, OUTPUT);
  digitalWrite (buzzerPin, LOW);
}

void redLED()
{
  digitalWrite (ledGreenPin, ledOff);
  digitalWrite (ledRedPin, ledOn);
}

void greenLED()
{
  digitalWrite (ledRedPin, ledOff);
  digitalWrite (ledGreenPin, ledOn);
}

void buzzerAlert()
{
  digitalWrite (buzzerPin, HIGH);
  delay (beepTime);
  digitalWrite (buzzerPin, LOW);
}

void updateAlerts (float level)
{
  bool needsAlert = false;
  if (inFault || level < reservoirLowPercent)
    needsAlert = true;

  if (!needsAlert)
  {
    alertActive = false;
    greenLED(); // normal operation
    return;
  }

  if (!alertActive || millis() - lastAlert >= alertInterval) // alerts on entry, then every alertInterval (10 mins)
  {
    alertActive = true;
    lastAlert = millis();
    redLED();
    buzzerAlert();
  }
}