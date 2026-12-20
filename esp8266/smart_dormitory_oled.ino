#include <ESP8266WiFi.h>
#include <WiFiUdp.h>
#include <DHT.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// WiFi 配置：上传前填写真实密码
const char* WIFI_SSID = "iqoo";
const char* WIFI_PASSWORD = "请填写你的WiFi密码";

// 服务器配置
const char* serverIP = "10.51.105.49";
const unsigned int udpPort = 8889;
const unsigned int tcpPort = 8890;

// 硬件引脚
#define DHTPIN 4
#define DHTTYPE DHT11
#define LED_PIN 14
#define FAN_DRIVER_PIN 12

// 已经测试正常的风扇控制电平
#define FAN_ON_LEVEL LOW
#define FAN_OFF_LEVEL HIGH

// OLED 配置
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDRESS 0x3C

Adafruit_SSD1306 display(
  SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET
);

bool displayReady = false;

DHT dht(DHTPIN, DHTTYPE);
WiFiUDP udp;
WiFiServer controlServer(tcpPort);

// 设备状态
bool ledState = false;
bool fanState = false;

// 温湿度数据
float currentTemperature = 0;
float currentHumidity = 0;
bool sensorValid = false;

// 定时上报
unsigned long lastReportTime = 0;
const unsigned long reportInterval = 5000;

// OLED 显示
void updateOLED() {
  if (!displayReady) return;

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("SMART DORMITORY");
  display.drawLine(0, 11, 127, 11, SSD1306_WHITE);

  display.setCursor(0, 16);
  display.print("Temperature:");

  display.setTextSize(2);
  display.setCursor(0, 27);

  if (sensorValid) {
    display.print(currentTemperature, 1);
    display.print(" C");
  } else {
    display.print("--.- C");
  }

  display.setTextSize(1);
  display.setCursor(0, 47);
  display.print("Humidity: ");

  if (sensorValid) {
    display.print(currentHumidity, 1);
    display.print("%");
  } else {
    display.print("--.-%");
  }

  display.setCursor(0, 57);
  display.print("F:");
  display.print(fanState ? "ON" : "OFF");
  display.print(" L:");
  display.print(ledState ? "ON" : "OFF");
  display.print(WiFi.status() == WL_CONNECTED ? " WiFi" : " NO");

  display.display();
}

// LED 控制
void controlLED(bool on) {
  ledState = on;
  digitalWrite(LED_PIN, on ? HIGH : LOW);

  Serial.println(on ? "LED ON" : "LED OFF");
  updateOLED();
}

// 风扇控制
void controlFan(bool on) {
  fanState = on;

  digitalWrite(
    FAN_DRIVER_PIN,
    on ? FAN_ON_LEVEL : FAN_OFF_LEVEL
  );

  Serial.println(on ? "FAN ON" : "FAN OFF");

  Serial.print("FAN GPIO12 LEVEL: ");
  Serial.println(on ? FAN_ON_LEVEL : FAN_OFF_LEVEL);

  updateOLED();
}

// TCP 控制
void handleControl() {
  WiFiClient client = controlServer.available();

  if (!client) return;

  client.setTimeout(1000);

  String command = client.readStringUntil('\n');
  command.trim();

  Serial.print("Received command: ");
  Serial.println(command);

  if (command == "LIGHT_ON") {
    controlLED(true);
    client.println("OK:LIGHT_ON");
  }
  else if (command == "LIGHT_OFF") {
    controlLED(false);
    client.println("OK:LIGHT_OFF");
  }
  else if (command == "FAN_ON") {
    controlFan(true);
    client.println("OK:FAN_ON");
  }
  else if (command == "FAN_OFF") {
    controlFan(false);
    client.println("OK:FAN_OFF");
  }
  else if (command == "GET_STATUS") {
    String response = "LED=";
    response += ledState ? "ON" : "OFF";
    response += ",FAN=";
    response += fanState ? "ON" : "OFF";

    client.println(response);

    Serial.print("Device Status: ");
    Serial.println(response);
  }
  else {
    client.println("ERROR:UNKNOWN_COMMAND");
    Serial.println("Unknown command!");
  }

  delay(10);
  client.stop();
}

// UDP 温湿度上报
void reportEnvironment() {
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();

  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("DHT11 read failed!");
    sensorValid = false;
    updateOLED();
    return;
  }

  currentTemperature = temperature;
  currentHumidity = humidity;
  sensorValid = true;

  Serial.println();
  Serial.println("========== Sensor Data ==========");

  Serial.print("Temperature: ");
  Serial.println(temperature);

  Serial.print("Humidity: ");
  Serial.println(humidity);

  updateOLED();

  String data = "ROOM=101,TEMP=";
  data += String(temperature, 1);
  data += ",HUMIDITY=";
  data += String(humidity, 1);

  Serial.print("UDP Data: ");
  Serial.println(data);

  udp.beginPacket(serverIP, udpPort);
  udp.print(data);

  if (udp.endPacket() == 1) {
    Serial.println("UDP packet sent!");
  } else {
    Serial.println("UDP packet send failed!");
  }

  Serial.println("=================================");
}

// WiFi 连接
void connectWiFi() {
  WiFi.mode(WIFI_STA);

  Serial.println("Connecting to WiFi...");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi connected!");

  Serial.print("ESP8266 IP: ");
  Serial.println(WiFi.localIP());

  updateOLED();
}

// 初始化
void setup() {
  Serial.begin(115200);
  delay(500);

  Serial.println();
  Serial.println("=================================");
  Serial.println("Smart Dormitory ESP8266");
  Serial.println("=================================");

  // D7 = SDA，D1 = SCL
  Wire.begin(13, 5);

  if (display.begin(
        SSD1306_SWITCHCAPVCC,
        OLED_ADDRESS
      )) {
    displayReady = true;

    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println("SMART DORMITORY");
    display.println();
    display.println("OLED Started!");
    display.display();

    Serial.println("OLED initialized!");
  } else {
    Serial.println("OLED initialization failed!");
  }

  pinMode(LED_PIN, OUTPUT);
  controlLED(false);

  pinMode(FAN_DRIVER_PIN, OUTPUT);
  controlFan(false);

  dht.begin();

  connectWiFi();

  udp.begin(udpPort);

  controlServer.begin();
  controlServer.setNoDelay(true);

  Serial.println("UDP port: 8889");
  Serial.println("TCP port: 8890");
  Serial.println("Smart Dormitory Started!");
  Serial.println("=================================");

  updateOLED();
}

// 主循环
void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi disconnected!");
    connectWiFi();
  }

  handleControl();

  unsigned long currentTime = millis();

  if (currentTime - lastReportTime >= reportInterval) {
    lastReportTime = currentTime;
    reportEnvironment();
  }

  delay(5);
}
