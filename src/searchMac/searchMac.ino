#include <WiFi.h>

void setup() {
  Serial.begin(115200);
  while (!Serial); // シリアル接続を待機
  WiFi.mode(WIFI_MODE_STA);
  Serial.println(WiFi.macAddress());
}

void loop() {
  WiFi.mode(WIFI_MODE_STA);
  Serial.println(WiFi.macAddress());
  delay(5);
}
