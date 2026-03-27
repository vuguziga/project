#include <LiquidCrystal_I2C.h>
#include <ESP8266WiFi.h>
#include <PubSubClient.h>
#include <Wire.h>


// --- Configuration ya WiFi na MQTT ---
const char* ssid = "samusure";
const char* password = "123454321";
const char* mqtt_server = "broker.hivemq.com"; // HiveMQ Public Broker

// --- Pins ---
const int buzzerPin = 14; // D5 kuri Lolin
LiquidCrystal_I2C lcd(0x27, 16, 2); // Shaka niba ari 0x27 cyangwa 0x3F

WiFiClient espClient;
PubSubClient client(espClient);

void setup_wifi() {
  delay(10);
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  Serial.println("\nWiFi Connected!");
}

void callback(char* topic, byte* payload, unsigned int length) {
  String message;
  for (int i = 0; i < length; i++) { message += (char)payload[i]; }
  
  Serial.println("Ubutumwa buje: " + message);

  // Kureba niba harimo ijambo "ON" (n'ubwo ryaba riri muri JSON)
  if (message.indexOf("ON") >= 0) {
    digitalWrite(buzzerPin, HIGH);
    lcd.setCursor(0, 1); lcd.print("Buzzer: ON ");
  } 
  else if (message.indexOf("OFF") >= 0) {
    digitalWrite(buzzerPin, LOW);
    lcd.setCursor(0, 1); lcd.print("Buzzer: OFF");
  }
}


void reconnect() {
  while (!client.connected()) {
    Serial.print("Connecting to MQTT...");
    if (client.connect("mqtt_g15")) {
      Serial.println("connected");
      client.subscribe("buzzer/cmd"); // Tegereza itegeko rya buzzer
    } else {
      delay(5000);
    }
  }
}

void setup() {
  pinMode(buzzerPin, OUTPUT);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("MQTT Lolin Ready");
  
  setup_wifi();
  client.setServer(mqtt_server, 1883);
  client.setCallback(callback);
}

void loop() {
  if (!client.connected()) { reconnect(); }
  client.loop();
}
