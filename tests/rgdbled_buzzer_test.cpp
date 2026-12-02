// RGB LED + buzzer test - Arduino Uno WiFi Rev2
// Schematic: R -> D9, G -> D10, B -> D6 (each through 220 ohm), K -> GND
//            Buzzer + -> D4, Buzzer - -> GND
// Serial Monitor at 9600 baud
 
const int RED_PIN    = 9;
const int GREEN_PIN  = 10;
const int BLUE_PIN   = 6;
const int BUZZER_PIN = 4;
 
const bool COMMON_ANODE  = false;  // true if LED long leg goes to 5V
const bool ACTIVE_BUZZER = false;  // true if buzzer beeps on plain HIGH (no tones)
 
void setColor(int r, int g, int b) {
  if (COMMON_ANODE) { r = 255 - r; g = 255 - g; b = 255 - b; }
  analogWrite(RED_PIN, r);
  analogWrite(GREEN_PIN, g);
  analogWrite(BLUE_PIN, b);
}
 
void beep(int freq, int ms) {
  if (ACTIVE_BUZZER) {
    digitalWrite(BUZZER_PIN, HIGH);
    delay(ms);
    digitalWrite(BUZZER_PIN, LOW);
  } else {
    tone(BUZZER_PIN, freq, ms);
    delay(ms);
  }
}
 
void show(const char* name, int r, int g, int b, int freq) {
  Serial.println(name);
  setColor(r, g, b);
  beep(freq, 150);
  delay(850);
}
 
void setup() {
  pinMode(RED_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(BLUE_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  Serial.begin(9600);
  Serial.println("RGB LED + buzzer test starting...");
}
 
void loop() {
  // Each color with its own beep pitch
  show("Red",    255,   0,   0, 262);
  show("Green",    0, 255,   0, 330);
  show("Blue",     0,   0, 255, 392);
  show("Yellow", 255, 255,   0, 440);
  show("Cyan",     0, 255, 255, 494);
  show("Purple", 255,   0, 255, 523);
  show("White",  255, 255, 255, 587);
  show("Off",      0,   0,   0, 0);   // silent
 
  // Smooth fade through the rainbow
  Serial.println("Fade");
  for (int i = 0; i < 256; i++) { setColor(255 - i, i, 0); delay(5); }
  for (int i = 0; i < 256; i++) { setColor(0, 255 - i, i); delay(5); }
  for (int i = 0; i < 256; i++) { setColor(i, 0, 255 - i); delay(5); }
  setColor(0, 0, 0);
 
  // Short tune
  Serial.println("Tune");
  int tune[] = {523, 659, 784, 1047};
  for (int i = 0; i < 4; i++) beep(tune[i], 150);
 
  delay(1500);
}
