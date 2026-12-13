#include <Arduino.h>
#include <esp_now.h>
#include <WiFi.h>

typedef struct dataS {
  int clutchValue;
  int breakValue;
  int gasValue;
} dataS;

dataS data;
portMUX_TYPE dataMux = portMUX_INITIALIZER_UNLOCKED;
bool dataReady = false;

void OnDataRecv(const uint8_t * mac, const uint8_t *incomingData, int len) {
  if (len != sizeof(data)) {
    Serial.println("ESP-NOW packet size mismatch");
    return;
  }

  dataS incoming;
  memcpy(&incoming, incomingData, sizeof(incoming));
  portENTER_CRITICAL(&dataMux);
  data = incoming;
  dataReady = true;
  portEXIT_CRITICAL(&dataMux);
}
 
void setup() {
  Serial.begin(115200);
  Serial2.begin(115200, SERIAL_8N1, 16, 17);
  
  WiFi.mode(WIFI_MODE_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }
  esp_now_register_recv_cb(OnDataRecv);
}
 
void loop() {
  dataS latest;
  bool sendData = false;
  portENTER_CRITICAL(&dataMux);
  if (dataReady) {
    latest = data;
    dataReady = false;
    sendData = true;
  }
  portEXIT_CRITICAL(&dataMux);

  if (sendData) {
    Serial2.printf("%d,%d,%d\n", latest.gasValue, latest.breakValue, latest.clutchValue);
  }
}