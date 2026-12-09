# Examples
- Under espnow/basic_led there is a simple example of pressing a button on one esp32 controlling the LED on another
- Under espnow/range_test there is a simple range test where the transmitter keeps sending a signal to the reciver under espnow/basic_led/receiver which continues to flash the LED until the two go out of range

# Resources
## General
- [Arduino Docs homepage](https://docs.arduino.cc/)
- [Arduino Serial API](https://docs.arduino.cc/language-reference/en/functions/communication/serial/) - For talking between the computer and the esp32/arduino
- [Examples of the Wifi API](https://github.com/espressif/arduino-esp32/tree/master/libraries/WiFi/examples)

## ESPNOW (Only works on ESP32 boards)
- [Arduino Docs for ESPNOW](https://docs.arduino.cc/tutorials/nano-esp32/esp-now/) - Includes simple example
- [Expressif Docs](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/network/esp_now.html) - From the company that designs ESP32
- [Online Tutorial](https://randomnerdtutorials.com/esp-now-esp32-arduino-ide/) - Provides simple step by step instructions
- [Tutorial how to get MAC address](https://randomnerdtutorials.com/get-change-esp32-esp8266-mac-address-arduino/) - Already included in most of the other tutorials
