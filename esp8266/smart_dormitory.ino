#include <ESP8266WiFi.h>
#include <WiFiUdp.h>
#include <DHT.h>

// Wi-Fi 配置
#include "secrets.h"

// 服务器配置
const char* serverIP = "10.139.200.49";
const unsigned int udpPort = 8889;
const unsigned int tcpPort = 8890;

// 硬件引脚
#define DHTPIN 4
#define DHTTYPE DHT11
#define LED_PIN 14

DHT dht(DHTPIN, DHTTYPE);

WiFiUDP udp;
WiFiServer controlServer(tcpPort);

unsigned long lastReportTime = 0;
const unsigned long reportInterval = 5000;

void setup() {
    Serial.begin(115200);

    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, LOW);

    dht.begin();

    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    Serial.println();
    Serial.print("Connecting to WiFi");

    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }

    Serial.println();
    Serial.println("WiFi connected successfully!");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());

    udp.begin(udpPort);
    Serial.println("UDP initialized!");

    controlServer.begin();
    Serial.println("TCP control server started!");
    Serial.print("TCP control port: ");
    Serial.println(tcpPort);
}

void handleControl() {
    WiFiClient client = controlServer.available();

    if (!client) {
        return;
    }

    client.setTimeout(2);

    String command = client.readStringUntil('\n');
    command.trim();

    Serial.print("Received command: ");
    Serial.println(command);

    if (command == "LIGHT_ON") {
        digitalWrite(LED_PIN, HIGH);
        client.println("OK:LIGHT_ON");
        Serial.println("LED ON");
    }
    else if (command == "LIGHT_OFF") {
        digitalWrite(LED_PIN, LOW);
        client.println("OK:LIGHT_OFF");
        Serial.println("LED OFF");
    }
    else {
        client.println("ERROR:UNKNOWN_COMMAND");
    }

    client.stop();
}

void reportEnvironment() {
    if (millis() - lastReportTime < reportInterval) {
        return;
    }

    lastReportTime = millis();

    float humidity = dht.readHumidity();
    float temperature = dht.readTemperature();

    if (isnan(humidity) || isnan(temperature)) {
        Serial.println("DHT11 read failed!");
        return;
    }

    char message[100];

    snprintf(
        message,
        sizeof(message),
        "ROOM=101,TEMP=%.1f,HUMIDITY=%.1f",
        temperature,
        humidity
    );

    udp.beginPacket(serverIP, udpPort);
    udp.write(message);
    udp.endPacket();

    Serial.print("UDP packet sent: ");
    Serial.println(message);
}

void loop() {
    if (WiFi.status() != WL_CONNECTED) {
        Serial.println("WiFi disconnected!");
        delay(1000);
        return;
    }

    handleControl();
    reportEnvironment();
}
