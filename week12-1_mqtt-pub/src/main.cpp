#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDR 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// WiFi Configuration
// WiFi (Wokwi simulator)
const char* ssid     = "Wokwi-GUEST";
const char* password = "";

// Public broker (works from Wokwi, no setup)
const char* mqtt_server = "broker.hivemq.com";
const int   mqtt_port   = 1883;

// Make topics UNIQUE, because public brokers are shared by everyone
const char* topic_temp = "amna_iot_7391/lab1/temp";
const char* topic_hum  = "amna_iot_7391/lab1/hum";
// DHT22 Configuration
#define DHT_PIN 19
#define DHT_TYPE DHT22

DHT dht(DHT_PIN, DHT_TYPE);

// MQTT Objects
WiFiClient espClient;
PubSubClient mqtt(espClient);

void setup() {
  Serial.begin(115200);

  // Initialize DHT22
  dht.begin();

  // Connect WiFi
  WiFi.begin(ssid, password);

  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected!");

  // Configure MQTT Broker
  mqtt.setServer(mqtt_server, mqtt_port);

  // Connect to MQTT Broker
  while (!mqtt.connected()) {
    Serial.print("Connecting to MQTT...");

    if (mqtt.connect("ESP32_Publisher_01")) {
      Serial.println("Connected!");
    } else {
      Serial.print("Failed. State: ");
      Serial.println(mqtt.state());
      delay(2000);
    }
  }
}

void loop() {

  // Maintain MQTT connection
  if (!mqtt.connected()) {
    while (!mqtt.connected()) {
      mqtt.connect("ESP32_Publisher_01");
      delay(1000);
    }
  }

  mqtt.loop();

  // Read DHT22
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("DHT22 reading failed!");
    delay(2000);
    return;
  }

  // Convert values into strings
  char tempString[10];
  char humString[10];

  dtostrf(temperature, 4, 1, tempString);
  dtostrf(humidity, 4, 1, humString);

  // Publish MQTT Messages
  mqtt.publish(topic_temp, tempString);
  mqtt.publish(topic_hum, humString);

  // Serial Monitor
  Serial.print("Temperature: ");
  Serial.println(tempString);

  Serial.print("Humidity: ");
  Serial.println(humString);

  Serial.println("----------------------");

  delay(5000);
}