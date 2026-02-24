/*************************************************************
  Project : ESP32-S3 MQTT Publisher
  Description : Publishes Temperature & Humidity every 1 second 
  to topic "myMessage" using Mosquitto Broker
  Hardware : ESP32-S3
  Author : Simon H. & Jacky L.
*************************************************************/

#include <WiFi.h>          // WiFi library for ESP32
#include <PubSubClient.h>  // MQTT library
#include "DHTSensor.h"
/************** WiFi Network Credentials ****************/
const char* ssid = "4ELAB";        // <-- Replace with your WiFi SSID
const char* password = "Htl1234!"; // <-- Replace with your WiFi Password

/************** MQTT Broker Settings *******************/
const char* mqtt_server_ip = "192.168.0.21";  // <-- Replace with your Broker IP address
const int mqtt_port = 1883;                     // Default MQTT port

/************** Object Declarations ********************/
WiFiClient wifiClient;         // Create a WiFi client
PubSubClient mqttClient(wifiClient);  // Create an MQTT client using WiFi

/************** Function to Connect to WiFi *************/
void connectToWiFi() {
  Serial.println("Connecting to WiFi...");
  WiFi.begin(ssid, password);

  // Wait until WiFi is connected
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

/************** Function to Reconnect to MQTT Broker *************/
void reconnectToMQTT() {
  // Keep trying to connect until successful
  while (!mqttClient.connected()) {
    

    // Attempt to connect with a client ID
    if (mqttClient.connect("ESP32_S3_Client")) {
      
    }
    else {
      Serial.print("failed with state ");
      Serial.print(mqttClient.state());
      Serial.println(". Retrying in 2 seconds...");
      delay(2000); // Wait before retrying
    }
  }
}



/************** Arduino Setup Function *************/
void setup() {
  Serial.begin(115200); // Start Serial Monitor
  delay(100);           // Short delay for stability

  sensorBegin();
  Serial.println("DHT Sensor gestartet");

  connectToWiFi();       // Connect to WiFi
  mqttClient.setServer(mqtt_server_ip, mqtt_port); // Set MQTT Broker
}

/************** Arduino Loop Function *************/
void loop() {
  // Ensure connection to MQTT server
  if(!mqttClient.connected()) {
    reconnectToMQTT();
  }
  mqttClient.loop(); // Keep the client alive

  // Publishing message every 1 second
  static unsigned long lastPublishTime = 0;
  unsigned long currentMillis = millis();

  if (currentMillis - lastPublishTime >= 1000){ // Check if 1 second passed
    lastPublishTime = currentMillis;             // Update the last publish time

    // Read values from the DHT sensor
    float humidity = readHumidity();
    float temperature = readTemperature();

    // Validate readings
    if (isnan(humidity) || isnan(temperature)) {
      Serial.println("Failed to read from DHT sensor");
    } else {
      // Print values to serial
      Serial.print("Temperature: ");
      Serial.print(temperature);
      Serial.print(" °C, Humidity: ");
      Serial.print(humidity);
      Serial.println(" %");

      // Build JSON payload and publish both values
      String outgoingMessage = String("{\"temperatur\":") + String(temperature, 2) + String(",\"humidity\":") + String(humidity, 2) + String("}");
      Serial.print("Publishing JSON to topic (myMessage): ");
      Serial.println(outgoingMessage);
      mqttClient.publish("myMessage", outgoingMessage.c_str()); // Publish JSON to topic
    }
  }
}