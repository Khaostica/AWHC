// AWHC relay test - Arduino Uno WiFi Rev2
// Wiring (from schematic):
//   Arduino D11 -> Relay IN1 -> Pump   (COM1 = +5V, NO1 = pump +)
//   Arduino D12 -> Relay IN2 -> Mister (COM2 = +5V, NO2 = mister +)
// Serial Monitor at 9600 baud
 
const int IN1_PUMP   = 11;   // Relay IN1 -> Pump
const int IN2_MISTER = 12;   // Relay IN2 -> Mister
 
const bool ACTIVE_LOW = true;  // most relay modules turn ON with LOW
 
void setRelay(int pin, bool on) {
  if (ACTIVE_LOW) on = !on;
  digitalWrite(pin, on ? HIGH : LOW);
}
 
void setDevices(bool pump, bool mister, const char* msg, unsigned long ms) {
  Serial.println(msg);
  setRelay(IN1_PUMP, pump);
  setRelay(IN2_MISTER, mister);
  delay(ms);
}
 
void setup() {
  // Start both relays OFF before enabling outputs
  setRelay(IN1_PUMP, false);
  setRelay(IN2_MISTER, false);
  pinMode(IN1_PUMP, OUTPUT);
  pinMode(IN2_MISTER, OUTPUT);
 
  Serial.begin(9600);
  Serial.println("AWHC relay test starting...");
}
 
void loop() {
  setDevices(true,  false, "IN1 ON  - Pump only",   3000);
  setDevices(false, true,  "IN2 ON  - Mister only", 5000);
  setDevices(true,  true,  "IN1 + IN2 ON - Both",   3000);
  setDevices(false, false, "All OFF",               3000);
}
