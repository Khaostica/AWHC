#include "comms.h"
#include "config.h"
#include "troubleshooting.h"
#include "settings.h"
#include "control.h"
#include "arduino_secrets.h"
#include <WiFiNINA.h>
#include <ArduinoMqttClient.h>

WiFiSSLClient wifiClient; // encrypted (TLS) connection
MqttClient mqttClient (wifiClient);

long lastConnectAttempt = 0;
int lastCountdown = -1; // last countdown second printed, -1 = no countdown running
long lastPublish = 0;
bool publishNow = true; // sends readings straight after connecting
bool statusSent = false; // sends the status straight after connecting
bool lastFault = false;

bool reservoirWasLow = false; // level was below reservoirLowPercent
bool refilling = false; // level just rose back above reservoirLowPercent
float peakLevel = 0; // highest level reached during the refill
long lastLevelRise = 0;

// builds a full Adafruit IO topic
String feedTopic (const char feed[])
{
  return String (SECRET_AIO_USERNAME) + "/feeds/" + feed;
}

void publishValue (const char feed[], String value)
{
  mqttClient.beginMessage (feedTopic (feed)); // starts a message to topic
  mqttClient.print (value); // writes the contents
  mqttClient.endMessage(); // finishes/sends the message
}

void requestLatest (const char feed[])
{
  mqttClient.beginMessage (feedTopic (feed) + "/get"); // Adafruit IO replies with the feed's last value
  mqttClient.print (""); // empty contents, the /get topic is the request
  mqttClient.endMessage(); // sends the request
}

void connectToAdafruit()
{
  if (WiFi.status() != WL_CONNECTED) // checks if the board is on Wi-Fi
  {
#ifdef SECRET_USERNAME
    WiFi.beginEnterprise (SECRET_SSID, SECRET_USERNAME, SECRET_PASS, SECRET_USERNAME); // WPA2-Enterprise (e.g. QueensU-Secure), netID as both the login and the identity, waits a few seconds
#else
    WiFi.begin (SECRET_SSID, SECRET_PASS); // joins the Wi-Fi network, waits a few seconds
#endif
    if (WiFi.status() != WL_CONNECTED)
    {
      String failure = "Wi-Fi connection failed (status " + String (WiFi.status()) + ", reason " + String (WiFi.reasonCode()) + ")"; // codes for troubleshooting
      printNetwork (failure.c_str());
      return;
    }

    printNetwork ("Wi-Fi connected");
  }

  if (!mqttClient.connect (aioServer, aioPort)) // logs in to Adafruit IO over TLS
  {
    printNetwork ("Adafruit IO connection failed");
    return;
  }

  mqttClient.subscribe (feedTopic (feedSoilLow)); // Adafruit IO forwards new values from this feed
  mqttClient.subscribe (feedTopic (feedSoilHigh));
  mqttClient.subscribe (feedTopic (feedHumidityLow));
  mqttClient.subscribe (feedTopic (feedHumidityHigh));
  mqttClient.subscribe (feedTopic (feedFaultReset));

  // catch up on slider changes made while offline
  requestLatest (feedSoilLow); // asks for this slider's last value
  requestLatest (feedSoilHigh);
  requestLatest (feedHumidityLow);
  requestLatest (feedHumidityHigh);

  publishNow = true;
  statusSent = false;
  printNetwork ("Connected to Adafruit IO");
}

void handleMessage()
{
  String topic = mqttClient.messageTopic(); // which feed the message came from
  String payload = "";
  while (mqttClient.available())
    payload += (char) mqttClient.read(); // reads the contents one char at a time

  int value = payload.toInt(); // string to int converter

  if (topic == feedTopic (feedFaultReset))
  {
    if (value == 1)
      resetFault(); // 0 is the button release, ignored
    return;
  }

  // min < max threshold checks
  if (topic == feedTopic (feedSoilLow) && value < soilHigh)
    soilLow = value;
  else if (topic == feedTopic (feedSoilHigh) && value > soilLow)
    soilHigh = value;
  else if (topic == feedTopic (feedHumidityLow) && value < humidityHigh)
    humidityLow = value;
  else if (topic == feedTopic (feedHumidityHigh) && value > humidityLow)
    humidityHigh = value;
  else
    return; // invalid value, nothing changed or saved

  storeTargets(); // saves the new targets to EEPROM
  printNetwork ("Targets updated from dashboard");
}

void setupComms()
{
  mqttClient.setUsernamePassword (SECRET_AIO_USERNAME, SECRET_AIO_KEY); // Adafruit IO login, used on every connect
  connectToAdafruit();
  lastConnectAttempt = millis(); // starts the reconnect timer once the attempt is done
}

void updateComms()
{
  if (WiFi.status() != WL_CONNECTED || !mqttClient.connected()) // offline check
  {
    long waited = millis() - lastConnectAttempt;

    if (waited >= reconnectInterval && digitalRead (pumpRelayPin) == relayOff) // won't retry connecting if pump is on because of reconnecting delays
    {
      if (lastCountdown >= 0)
        endCountdown(); // ends the countdown line before the attempt's message
      lastCountdown = -1;

      connectToAdafruit();
      lastConnectAttempt = millis(); // timed from the end of the attempt, since joining Wi-Fi takes a few seconds
      return;
    }

    // countdown to the next attempt, e.g. "10, 9, 8"
    int secondsLeft = (reconnectInterval - waited + 999) / 1000; // rounded up to whole seconds
    if (secondsLeft < 0)
      secondsLeft = 0;

    if (secondsLeft != lastCountdown)
    {
      printCountdown (secondsLeft, lastCountdown < 0);
      lastCountdown = secondsLeft;
    }
    return;
  }

  if (mqttClient.parseMessage() > 0) // checks for a new message and keeps connection alive
    handleMessage();

  if (!statusSent || inFault != lastFault) // just connected / fault state changed
  {
    int status = statusNormal;
    if (inFault)
      status = statusFault;

    publishValue (feedSystemStatus, String (status));
    statusSent = true;
    lastFault = inFault; // used to detect a potential future change
  }
}

// true once a refill is done: the level went from below to above reservoirLowPercent and stopped rising for refillSettleTime
bool refillFinished (float level)
{
  if (level < 0)
    return false; // sensor error

  if (level < reservoirLowPercent)
  {
    reservoirWasLow = true;
    refilling = false;
    return false;
  }

  if (reservoirWasLow) // just rose back above the threshold, refill started
  {
    reservoirWasLow = false;
    refilling = true;
    peakLevel = level;
    lastLevelRise = millis();
    return false;
  }

  if (!refilling)
    return false;

  if (level > peakLevel) // still filling
  {
    peakLevel = level;
    lastLevelRise = millis();
    return false;
  }

  if (millis() - lastLevelRise >= refillSettleTime)
  {
    refilling = false;
    return true;
  }

  return false;
}

void publishReadings (float moisture, float humidity, float level)
{
  if (refillFinished (level))
  {
    publishNow = true; // publishes right away so the dashboard shows when the reservoir was refilled
    level = peakLevel;
  }

  if (!mqttClient.connected())
    return; // offline, readings are skipped

  if (!publishNow && millis() - lastPublish < publishInterval) // less than publishInterval since the last publish, unless just connected or refilled
    return;

  publishNow = false;
  lastPublish = millis();

  // readings of -1 are sensor errors; not sent to dashboard
  if (moisture >= 0)
    publishValue (feedSoilMoisture, String (moisture, 1)); // 1 decimal place, e.g. "45.2"
  if (humidity >= 0)
    publishValue (feedHumidity, String (humidity, 1));
  if (level >= 0)
    publishValue (feedReservoirLevel, String (level, 1));
}