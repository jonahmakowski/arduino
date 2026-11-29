/*
This code makes the light (on the other esp32) turn on the when the button (on this esp32) is pressed.
*/

#include <esp_now.h>
#include <WiFi.h>

#define BUTTON_PIN 0
#define LED_PIN 2

typedef struct Message {
  bool light_on;
} Message;

uint8_t broadcastAddress[] = {0xF4, 0x65, 0x0B, 0x41, 0xC5, 0xB0}; // F4:65:0B:41:C5:B0

esp_now_peer_info_t peerInfo;

bool previous_button_state = false;

void on_data_sent(const wifi_tx_info_t *info, esp_now_send_status_t status) {
  Serial.print("\r\nLast Packet Send Status:\t");
  if (status == ESP_NOW_SEND_SUCCESS) {
    digitalWrite(LED_PIN, previous_button_state ? HIGH : LOW);
    Serial.println("Delivery Success");
  } else {
    Serial.println("Delivery Fail");
  }
}

void setup() {
  Serial.begin(115200);

  Serial.println("Transmitter");

  WiFi.mode(WIFI_MODE_STA);
  WiFi.begin();

  Serial.print("Mac Address is: ");
  Serial.println(WiFi.macAddress());

  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  esp_now_register_send_cb(on_data_sent);

  // Add peer
  memcpy(peerInfo.peer_addr, broadcastAddress, 6);
  peerInfo.channel = 0;  
  peerInfo.encrypt = false;
        
  if (esp_now_add_peer(&peerInfo) != ESP_OK){
    Serial.println("Failed to add peer");
    return;
  }

  // Setup bins to access button + led
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  int button_state = digitalRead(BUTTON_PIN);
  bool new_button_state = button_state == HIGH ? true : false;
  if (new_button_state != previous_button_state) {
    Message data;
    data.light_on = new_button_state;
    esp_err_t result = esp_now_send(broadcastAddress, (uint8_t *) &data, sizeof(data));

    previous_button_state = new_button_state;
    
    if (result == ESP_OK) {
      Serial.println("Sent with success");
    } else {
      Serial.println("Error sending the data");
    }
  }
}
