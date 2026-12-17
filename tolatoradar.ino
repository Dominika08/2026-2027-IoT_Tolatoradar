#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>


// wifi beallitasok

const char* WIFI_SSID = "change_me";
const char* WIFI_PASSWORD = "change_me";

// thingsboard edge szerver

const char* TB_SERVER = "change_me";
const int TB_PORT = 11883;

// thingsboard edge access token

const char* ACCESS_TOKEN = "change_me";

// gpio kiosztas

#define TRIG_PIN 13
#define ECHO_PIN 14

#define GREEN_LED 32
#define YELLOW_LED 33
#define RED_LED 25

#define BUZZER_PIN 26

// mqtt

WiFiClient espClient;
PubSubClient mqttClient(espClient);

bool buzzerEnabled = true;
bool buzzerActive = false;

unsigned long lastTelemetry = 0;
unsigned long lastMeasurement = 0;

const unsigned long TELEMETRY_INTERVAL = 2000;
const unsigned long MEASUREMENT_INTERVAL = 100;

// tavolsag es allapot

float distance = -1;
String zone = "unknown";

unsigned long lastLedToggle = 0;
unsigned long lastBuzzerToggle = 0;

bool ledState = false;
bool buzzerState = false;

unsigned long ledInterval = 700;
unsigned long buzzerInterval = 0;

// wifi

void connectWiFi() {
  Serial.print("WiFi csatlakozas");

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi csatlakoztatva!");
  Serial.print("ESP32 IP: ");
  Serial.println(WiFi.localIP());
}

// mqtt kapcsolat

void connectMQTT() {
  while (!mqttClient.connected()) {
    Serial.print("MQTT csatlakozas...");

    if (mqttClient.connect("ESP32_Tolatoradar",
                           ACCESS_TOKEN, nullptr)) {

      Serial.println("sikeres!");

      mqttClient.subscribe("v1/devices/me/rpc/request/+");

    } else {
      Serial.print("hiba, kod: ");
      Serial.println(mqttClient.state());
      delay(2000);
    }
  }
}

// rpc buzzer vezerlese

void callback(char* topic, byte* payload, unsigned int length) {

  String message;

  for (unsigned int i = 0; i < length; i++) {
    message += (char)payload[i];
  }

  Serial.print("RPC uzenet: ");
  Serial.println(message);

  JsonDocument doc;

  DeserializationError error = deserializeJson(doc, message);

  if (error) {
    Serial.println("Hibas JSON!");
    return;
  }

  String method = doc["method"] | "";

  if (method == "setBuzzerEnabled") {

    if (doc["params"].is<bool>()) {
      buzzerEnabled = doc["params"].as<bool>();
    }
    else if (doc["params"].is<JsonObject>()) {
      buzzerEnabled =
        doc["params"]["enabled"] | true;
    }

    Serial.print("Buzzer engedelyezve: ");
    Serial.println(buzzerEnabled ? "IGEN" : "NEM");

    if (!buzzerEnabled) {
      digitalWrite(BUZZER_PIN, LOW);
      buzzerState = false;
      buzzerActive = false;
    }

    // rpc valasz
    String topicString = String(topic);
    String requestId = topicString.substring(
      topicString.lastIndexOf('/') + 1
    );

    String responseTopic =
      "v1/devices/me/rpc/response/" + requestId;

    StaticJsonDocument<64> response;
    response["buzzerEnabled"] = buzzerEnabled;

    char buffer[64];
    serializeJson(response, buffer);

    mqttClient.publish(responseTopic.c_str(), buffer);
  }
}

// ultrahangos meres

float measureDistance() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration =
    pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) {
    return -1;
  }

  float measuredDistance = duration * 0.0343 / 2;

  if (measuredDistance > 400 || measuredDistance < 2) {
    return -1;
  }

  return measuredDistance;
}

// led-ek es buzzer allapotanak beallitasa

void updateZone() {

  if (distance < 0) {
    zone = "unknown";
    ledInterval = 0;
    buzzerInterval = 0;
    buzzerActive = false;
    return;
  }

  if (distance > 100) {
    zone = "safe";
    ledInterval = 700;
    buzzerInterval = 0;
  }
  else if (distance > 60) {
    zone = "far";
    ledInterval = 500;
    buzzerInterval = 400;
  }
  else if (distance > 30) {
    zone = "medium";
    ledInterval = 300;
    buzzerInterval = 180;
  }
  else if (distance > 10) {
    zone = "near";
    ledInterval = 120;
    buzzerInterval = 70;
  }
  else {
    zone = "danger";
    ledInterval = 100;
    buzzerInterval = 0;
    buzzerActive = true;
  }
}

// led-ek vezerlese

void updateLEDs() {

  unsigned long now = millis();

  if (distance < 0) {
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(YELLOW_LED, LOW);
    digitalWrite(RED_LED, LOW);
    return;
  }

  if (now - lastLedToggle >= ledInterval) {

    lastLedToggle = now;
    ledState = !ledState;

    digitalWrite(GREEN_LED,
      (distance > 60) ? ledState : LOW);

    digitalWrite(YELLOW_LED,
      (distance <= 60 && distance > 30) ? ledState : LOW);

    digitalWrite(RED_LED,
      (distance <= 30) ? ledState : LOW);
  }
}

// buzzer vezerlese

void updateBuzzer() {

  unsigned long now = millis();

  if (!buzzerEnabled || distance < 0 ||
      distance > 100) {

    digitalWrite(BUZZER_PIN, LOW);
    buzzerState = false;
    buzzerActive = false;
    return;
  }

  buzzerActive = true;

  // 10 cm alatt sipolas
  if (distance <= 10) {
    digitalWrite(BUZZER_PIN, HIGH);
    buzzerState = true;
    return;
  }

  // szaggatott sipolas
  if (now - lastBuzzerToggle >= buzzerInterval) {

    lastBuzzerToggle = now;
    buzzerState = !buzzerState;

    digitalWrite(BUZZER_PIN,
      buzzerState ? HIGH : LOW);
  }
}

// telemetria kuldese

void sendTelemetry() {

  StaticJsonDocument<256> doc;

  doc["distance"] = distance;
  doc["buzzerEnabled"] = buzzerEnabled;
  doc["buzzerActive"] = buzzerActive;
  doc["zone"] = zone;

  char buffer[256];

  serializeJson(doc, buffer);

  mqttClient.publish(
    "v1/devices/me/telemetry",
    buffer
  );

  Serial.print("Telemetria: ");
  Serial.println(buffer);
}

// setup

void setup() {

  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(TRIG_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(YELLOW_LED, LOW);
  digitalWrite(RED_LED, LOW);

  connectWiFi();

  mqttClient.setServer(TB_SERVER, TB_PORT);
  mqttClient.setCallback(callback);
  mqttClient.setBufferSize(512);

  connectMQTT();

  Serial.println("Tolatoradar elindult!");
}

// loop

void loop() {

  if (WiFi.status() != WL_CONNECTED) {
    connectWiFi();
  }

  if (!mqttClient.connected()) {
    connectMQTT();
  }

  mqttClient.loop();

  unsigned long now = millis();

  // tavolsagmeres
  if (now - lastMeasurement >= MEASUREMENT_INTERVAL) {

    lastMeasurement = now;

    distance = measureDistance();

    updateZone();

    if (distance >= 0) {
      Serial.print("Tavolsag: ");
      Serial.print(distance);
      Serial.print(" cm | Zona: ");
      Serial.println(zone);
    } else {
      Serial.println("Nincs ervenyes meres!");
    }
  }

  // led-ek es buzzer
  updateLEDs();
  updateBuzzer();

  // telemetria
  if (now - lastTelemetry >= TELEMETRY_INTERVAL) {

    lastTelemetry = now;
    sendTelemetry();
  }
}