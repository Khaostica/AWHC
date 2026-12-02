#include <DHT.h>

DHT dht (2, DHT11);

void setup()
{
  Serial.begin (9600);
  dht.begin();

  pinMode (12, OUTPUT);
  digitalWrite (12, LOW);
}

void loop()
{
  Serial.println (dht.readHumidity());
  delay (800);
}
