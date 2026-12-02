// Pin definitions (PWM pins on Uno WiFi Rev2)
const int redPin = 9;
const int greenPin = 10;
const int bluePin = 11;
 
// Set to true if your longest LED leg connects to 5V instead of GND
const bool COMMON_ANODE = false;
 
void setup() {
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
}
 
void loop() {
  // Test Red
  setColor(255, 0, 0);
  delay(1000);
 
  // Test Green
  setColor(0, 255, 0);
  delay(1000);
 
  // Test Blue
  setColor(0, 0, 255);
  delay(1000);
 
  // Test White (All channels on)
  setColor(255, 255, 255);
  delay(1000);
 
  // Turn Off
  setColor(0, 0, 0);
  delay(1000);
}
 
void setColor(int red, int green, int blue) {
  if (COMMON_ANODE) {
    red = 255 - red;
    green = 255 - green;
    blue = 255 - blue;
  }
  analogWrite(redPin, red);
  analogWrite(greenPin, green);
  analogWrite(bluePin, blue);
}
