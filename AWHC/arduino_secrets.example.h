// Copy this file to arduino_secrets.h in the same folder and fill in your values.
// arduino_secrets.h is gitignored. Never commit real credentials.

#pragma once // since there are duplicate includes of arduino_secrets.h

#define SECRET_SSID         "network-name"
#define SECRET_PASS         "network-password"

// Leave SECRET_USERNAME empty ("") for a normal network (home Wi-Fi, hotspot).
// For QueensU-Secure, set SECRET_SSID to "QueensU-Secure", SECRET_PASS to your netID password, and SECRET_USERNAME to your netID.
#define SECRET_USERNAME     ""

#define SECRET_AIO_USERNAME "adafruit-io-username"
#define SECRET_AIO_KEY      "adafruit-io-key"