#include <Wire.h>
#include <MPU6050.h>
#include <esp_now.h>
#include <WiFi.h>

// MAC address of the Receiver ESP32 (Update with the receiver's MAC address)
uint8_t receiverAddress[] = {0xCC, 0x7B, 0x5C, 0xF0, 0x57, 0x34}; // Receiver MAC address

MPU6050 mpu(0x69);  // Use the correct I2C address (0x69) for the MPU6050

// Struct to hold gesture data
typedef struct {
  float pitch;
  float roll;
  float yaw;
} GestureData;

GestureData gesture;  // Correct declaration of the `gesture` struct

// Callback function to handle send status
void onSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  Serial.print("Send Status: ");
  if (status == ESP_NOW_SEND_SUCCESS) {
    Serial.println("Success");
  } else {
    Serial.println("Fail");
  }
}

void setup() {
  Serial.begin(115200);

  // Initialize Wire library and MPU6050 sensor
  Wire.begin();
  mpu.initialize();  // Use the correct I2C address (0x69)

  // Check if MPU6050 is connected successfully
  if (!mpu.testConnection()) {
    Serial.println("MPU6050 connection failed!");
    while (1);
  }

  // Initialize Wi-Fi in STA mode
  WiFi.mode(WIFI_STA);

  // Initialize ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  // Add receiver peer
  esp_now_peer_info_t peerInfo;
  memcpy(peerInfo.peer_addr, receiverAddress, 6);
  peerInfo.channel = 0;  // Use the default channel
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Failed to add peer");
    return;
  }

  // Register callback for send status
  esp_now_register_send_cb(onSent);
}

void loop() {
  // Declare integer variables to hold rotation data
  int16_t ax, ay, az, gx, gy, gz;

  // Read accelerometer and gyroscope values from MPU6050
  mpu.getRotation(&gx, &gy, &gz);  // Get gyroscope data
  mpu.getAcceleration(&ax, &ay, &az);  // Get accelerometer data

  // Convert accelerometer data to angles (pitch and roll)
  gesture.pitch = atan2(ay, az) * 180.0 / PI;  // Pitch angle
  gesture.roll = atan2(ax, az) * 180.0 / PI;   // Roll angle
  gesture.yaw = gz;  // Use gyroscope yaw data (you can process it further)

  // Send the gesture data to the receiver
  esp_now_send(receiverAddress, (uint8_t *)&gesture, sizeof(gesture));

  // Print data for debugging
  Serial.print("Pitch: ");
  Serial.print(gesture.pitch);
  Serial.print(" Roll: ");
  Serial.print(gesture.roll);
  Serial.print(" Yaw: ");
  Serial.println(gesture.yaw);

  delay(100);  // Wait before sending the next data
}
