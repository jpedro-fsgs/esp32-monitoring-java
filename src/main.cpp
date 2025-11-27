#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include "DHT.h"
#include "credentials.h"

#define DHT22PIN 25
#define LDR_ANALOG 35

#define DHTTYPE DHT22

DHT dht(DHT22PIN, DHTTYPE);

const char *mqtt_server = "192.168.0.28";

WiFiClient espClient;
PubSubClient client(espClient);

void callback(char *topic, byte *payload, unsigned int length)
{
  Serial.print("Mensagem recebida: ");
  for (int i = 0; i < length; i++)
    Serial.print((char)payload[i]);
  Serial.println();
}

void setup()
{
  Serial.begin(9600);
  dht.begin();
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(1000);
    Serial.println("Conectando ao WiFi...");
  }
  Serial.println("Conectado ao WiFi");

  Serial.print("Endereço IP: ");
  Serial.println(WiFi.localIP());

  Serial.println("Conectando ao servidor MQTT...");
  client.setServer(mqtt_server, 1883);
  client.setCallback(callback);

  while (!client.connected())
  {
    client.connect("ESP32Client");
  }
  Serial.println("Conectado ao servidor MQTT");

  client.subscribe("ESP32/message");
}

void loop()
{
  int valor = analogRead(LDR_ANALOG);
  float luminosidade = (4095 - valor) * 100 / 4095;
  float umidade = dht.readHumidity();
  float temperatura = dht.readTemperature();

  client.loop();
  client.publish("ESP32/luminosidade", String(luminosidade).c_str());
  client.publish("ESP32/umidade", String(umidade).c_str());
  client.publish("ESP32/temperatura", String(temperatura).c_str());

  delay(2000);
}
