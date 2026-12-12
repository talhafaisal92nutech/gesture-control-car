#include <WiFi.h>

void setup() {
  Serial.begin(115200);
  delay(1000);  // Wait for serial monitor to open

  // Get MAC address
  uint8_t mac[6];
  WiFi.macAddress(mac);

  Serial.print("MAC Address: ");
  for (int i = 0; i < 6; i++) {
    if (mac[i] < 16) {
      Serial.print("0");
    }
    Serial.print(mac[i], HEX);
    if (i < 5) {
      Serial.print(":");
    }
  }
  Serial.println();
}

void loop() {
  // Nothing to do here
}
