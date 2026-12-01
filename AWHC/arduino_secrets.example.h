// Copy this file to arduino_secrets.h in the same folder and fill in your values.
// arduino_secrets.h is gitignored. Never commit real credentials.

#pragma once // since there are duplicate includes of arduino_secrets.h

#define SECRET_SSID         "network-name"
#define SECRET_PASS         "network-password"

// Use below for QueensU-Secure (uncomment the SECRET_USERNAME line), leave as-is otherwise
// set SECRET_SSID to "QueensU-Secure" and SECRET_PASS to your netID password.
// #define SECRET_USERNAME     "netID"

#define SECRET_AIO_USERNAME "adafruit-io-username"
#define SECRET_AIO_KEY      "adafruit-io-key"