/*
This code makes the light (on this esp32) turn on the when the button (on the other esp32) is pressed.
*/

#include <esp_now.h>
#include <WiFi.h>

#define LED_PIN 2

typedef struct Message {
  bool light_on;
} Message;

void on_data_recv(const esp_now_recv_info *info, const uint8_t *incomingData, int len) {
  if (len != sizeof(Message)) {
    Serial.println("Invalid message");
    return;
  }

  Message data;
  memcpy(&data, incomingData, sizeof(data));
  digitalWrite(LED_PIN, data.light_on ? HIGH : LOW);
}

void setup() {
  Serial.begin(115200);

  Serial.println("Receiver");

  WiFi.mode(WIFI_MODE_STA);
  WiFi.begin();

  Serial.print("Mac Address is: ");
  Serial.println(WiFi.macAddress());

  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  esp_now_register_recv_cb(on_data_recv);

  // Setup bins to access led
  pinMode(LED_PIN, OUTPUT);
}

void loop() {

}
