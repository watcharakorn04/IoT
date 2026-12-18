#include <WiFi.h>
#include "ThingSpeak.h"
#include "DHT.h"

#define DHTPIN 5
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

char ssid[] = "Wokwi-GUEST";
char pass[] = "";
unsigned long myChannelNumber = 3623701;
const char * myWriteAPIKey = "G85T4OKCZON08QCN";

int keyIndex = 0;

WiFiClient client;

void setup() {
  Serial.begin(115200); //Initialize serial
  dht.begin();
  WiFi.mode(WIFI_STA);
  ThingSpeak.begin(client);
  Serial.println("Connecting to ");
  Serial.println(ssid);
  WiFi.begin(ssid, pass);

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.println("WiFi connected");
}

void loop() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();
  Serial.print("Temperature= ");
  Serial.print(t);
  Serial.print(" °C : Humidity= ");
  Serial.print(h);
  Serial.println(" %");
  ThingSpeak.setField(1, t);
  ThingSpeak.setField(2, h);
  thingspeak_multi_write();
  delay(5000);
}

void wifi_reconnect() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.print("Attempting to connect to SSID: ");
    Serial.println(ssid);
    while (WiFi.status() != WL_CONNECTED) {
      WiFi.begin(ssid, pass);
      Serial.print(".");
      delay(5000);
    }
    Serial.println("\nConnected.");
  }
}

void thingspeak_single_write(byte ch, int value) {
  int x = ThingSpeak.writeField(myChannelNumber, ch, value, myWriteAPIKey);
  if (x == 200) {
    Serial.println("Channel " + String(ch) + " update value " + String(value) + " successful.");
  }
  else {
    Serial.println("Problem updating channel. HTTP error code " + String(x));
  }
}

void thingspeak_multi_write() {
  int x = ThingSpeak.writeFields(myChannelNumber, myWriteAPIKey);
  if (x == 200) {
    Serial.println("Multichannel update successful.");
  }
  else {
    Serial.println("Problem updating channel. HTTP error code " + String(x));
  }
}