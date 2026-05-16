#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <Wire.h>

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#include <DHT.h>

// ================= WIFI =================
#define WIFI_SSID "Wokwi-GUEST"
#define WIFI_PASSWORD ""

// ================= FIREBASE =================
#define DATABASE_URL "https://iot003-80d72-default-rtdb.asia-southeast1.firebasedatabase.app/"

// ================= DHT22 =================
#define DHTPIN 4
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

// ================= OLED =================
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// ================= BUZZER =================
#define BUZZER_PIN 18

WiFiClientSecure secureClient;

// ================= VARIABLES =================
float threshold = 30.0;

// ================= FIREBASE URL =================
String makeUrl(String path) {
  String base = DATABASE_URL;

  if (base.endsWith("/")) {
    base.remove(base.length() - 1);
  }

  return base + path + ".json";
}

// ================= OLED MESSAGE =================
void showMessage(
  String line1,
  String line2 = "",
  String line3 = "",
  String line4 = ""
) {

  display.clearDisplay();

  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 0);
  display.println(line1);

  display.setCursor(0, 16);
  display.println(line2);

  display.setCursor(0, 32);
  display.println(line3);

  display.setCursor(0, 48);
  display.println(line4);

  display.display();
}

// ================= WIFI =================
void connectWiFi() {

  showMessage("Dang ket noi WiFi");

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  Serial.print("Connecting");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi connected");

  showMessage(
    "WiFi Connected",
    WiFi.localIP().toString()
  );

  delay(1500);
}

// ================= FIREBASE GET =================
String firebaseGET(String path) {

  HTTPClient http;

  String url = makeUrl(path);

  http.begin(secureClient, url);

  int httpCode = http.GET();

  String payload = "";

  if (httpCode > 0) {
    payload = http.getString();
  }
  else {
    Serial.print("GET failed: ");
    Serial.println(http.errorToString(httpCode));
  }

  http.end();

  return payload;
}

// ================= FIREBASE PUT FLOAT =================
bool firebasePUTFloat(String path, float value) {

  HTTPClient http;

  String url = makeUrl(path);

  http.begin(secureClient, url);

  http.addHeader("Content-Type", "application/json");

  int httpCode = http.PUT(String(value));

  http.end();

  return httpCode == 200;
}

// ================= FIREBASE PUT STRING =================
bool firebasePUTString(String path, String value) {

  HTTPClient http;

  String url = makeUrl(path);

  http.begin(secureClient, url);

  http.addHeader("Content-Type", "application/json");

  String jsonValue = "\"" + value + "\"";

  int httpCode = http.PUT(jsonValue);

  http.end();

  return httpCode == 200;
}

// ================= SETUP =================
void setup() {

  Serial.begin(115200);

  // ===== DHT =====
  dht.begin();

  // ===== BUZZER =====
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  // ===== OLED =====
  Wire.begin(21, 22);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {

    Serial.println("OLED failed");

    while (true);
  }

  // ===== HTTPS =====
  secureClient.setInsecure();

  showMessage("Khoi dong he thong");

  delay(1000);

  // ===== WIFI =====
  connectWiFi();
}

// ================= LOOP =================
void loop() {

  // ===== READ SENSOR =====
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  // ===== CHECK SENSOR =====
  if (isnan(temperature) || isnan(humidity)) {

    Serial.println("DHT Error");

    showMessage(
      "Loi DHT22",
      "Khong doc duoc"
    );

    delay(2000);

    return;
  }

  // ===== GET THRESHOLD =====
  String thresholdData = firebaseGET("/setting/threshold");

  if (thresholdData.length() > 0 && thresholdData != "null") {
    threshold = thresholdData.toFloat();
  }

  Serial.print("Threshold: ");
  Serial.println(threshold);

  // ===== ALARM CHECK =====
  String alarmStatus;

  if (temperature > threshold) {

    digitalWrite(BUZZER_PIN, HIGH);

    alarmStatus = "Bao dong";
  }
  else {

    digitalWrite(BUZZER_PIN, LOW);

    alarmStatus = "An toan";
  }

  // ===== SEND DATA TO FIREBASE =====
  firebasePUTFloat("/sensor/temperature", temperature);

  firebasePUTFloat("/sensor/humidity", humidity);

  firebasePUTString("/status/alarm", alarmStatus);

  // ===== OLED DISPLAY =====
  showMessage(
    "Cold Storage",
    "Temp: " + String(temperature) + " C",
    "Hum : " + String(humidity) + " %",
    alarmStatus
  );

  // ===== SERIAL =====
  Serial.println("====== DATA ======");

  Serial.print("Temperature: ");
  Serial.println(temperature);

  Serial.print("Humidity: ");
  Serial.println(humidity);

  Serial.print("Alarm: ");
  Serial.println(alarmStatus);

  delay(2000);
}
