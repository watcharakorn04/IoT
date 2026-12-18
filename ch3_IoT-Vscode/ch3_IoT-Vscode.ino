#include "DHT.h"

#define red_led 2
#define yel_led 3
#define gre_led 4
#define dht_pin 13

#define DHTTYPE DHT11

DHT dhts(dht_pin, DHTTYPE);

void setup()
{
  Serial.begin(9600);

  pinMode(red_led, OUTPUT);
  pinMode(yel_led, OUTPUT);
  pinMode(gre_led, OUTPUT);

  dhts.begin();
}

void loop()
{
  float humidity = dhts.readHumidity();
  float temperature = dhts.readTemperature();

  if (isnan(humidity) || isnan(temperature))
  {
    Serial.println("Failed to read from DHT sensor!");
    return;
  }
  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.print(" %");
  Serial.print(" | Temperature: ");
  Serial.print(temperature);
  Serial.println(" *C");

    if (temperature > 27 && humidity > 80) {
    digitalWrite(red_led, HIGH);
    digitalWrite(yel_led, HIGH);
    delay(500);

    digitalWrite(red_led, LOW);
    digitalWrite(yel_led, LOW);
    delay(500);

    digitalWrite(gre_led, LOW);
  }
  else if (temperature > 27) {
    digitalWrite(red_led, HIGH);
    delay(500);
    digitalWrite(red_led, LOW);
    delay(500);

    digitalWrite(yel_led, LOW);
    digitalWrite(gre_led, LOW);
  }else if (humidity > 80) {
    digitalWrite(yel_led, HIGH);
    delay(500);
    digitalWrite(yel_led, LOW);
    delay(500);

    digitalWrite(red_led, LOW);
    digitalWrite(gre_led, LOW);
  }else {
    digitalWrite(gre_led, HIGH);
    delay(500);
    digitalWrite(gre_led, LOW);
    delay(500);

    digitalWrite(red_led, LOW);
    digitalWrite(yel_led, LOW);
  }



}