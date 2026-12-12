#include <esp_now.h>
#include <WiFi.h>

// Motor control pins
const int motorA1 = 32;  // IN1 (Left Motor)
const int motorA2 = 33;  // IN2
const int motorB1 = 25;  // IN3 (Right Motor)
const int motorB2 = 26;  // IN4
const int ENA = 27;      // Speed control for Left Motor
const int ENB = 14;      // Speed control for Right Motor

// Default motor speeds (adjustable)
int leftMotorSpeed = 200;
int rightMotorSpeed = 200;

// Struct to hold gesture data
typedef struct {
  float pitch;
  float roll;
  float yaw;
} GestureData;

GestureData gesture;  // Gesture data struct
unsigned long lastPacketTime = 0;  // for the signal-loss failsafe

// Function to manually set motor speeds
void setMotorSpeed(int leftSpeed, int rightSpeed) {
  leftMotorSpeed = leftSpeed;
  rightMotorSpeed = rightSpeed;
}

// Callback function to handle received data
void onDataReceived(const esp_now_recv_info* recv_info, const uint8_t* data, int len) {
  memcpy(&gesture, data, sizeof(gesture));
  lastPacketTime = millis();

  // Debugging: Print the received gesture data
  Serial.print("Pitch: ");
  Serial.print(gesture.pitch);
  Serial.print(" Roll: ");
  Serial.print(gesture.roll);
  Serial.print(" Yaw: ");
  Serial.println(gesture.yaw);

  // Control the motors based on pitch and roll
  controlCar();
}

// Function to control the car's movement
void controlCar() {
  if (gesture.pitch > 10) {
    forward();  // Move forward
  } else if (gesture.pitch < -10) {
    backward(); // Move backward
  } else if (gesture.roll > 10) {
    turnLeft(); // Turn left
  } else if (gesture.roll < -10) {
    turnRight(); // Turn right
  } else {
    stopMotors();
  }
}

// Motor control functions using the set speeds
void forward() {
  analogWrite(ENA, leftMotorSpeed);
  analogWrite(ENB, rightMotorSpeed);
  digitalWrite(motorA1, HIGH);
  digitalWrite(motorA2, LOW);
  digitalWrite(motorB1, HIGH);
  digitalWrite(motorB2, LOW);
}

void backward() {
  analogWrite(ENA, leftMotorSpeed);
  analogWrite(ENB, rightMotorSpeed);
  digitalWrite(motorA1, LOW);
  digitalWrite(motorA2, HIGH);
  digitalWrite(motorB1, LOW);
  digitalWrite(motorB2, HIGH);
}

void turnLeft() {
  analogWrite(ENA, leftMotorSpeed / 2); // Reduce left motor speed
  analogWrite(ENB, rightMotorSpeed);    // Full right motor speed
  digitalWrite(motorA1, LOW);
  digitalWrite(motorA2, HIGH);
  digitalWrite(motorB1, HIGH);
  digitalWrite(motorB2, LOW);
}

void turnRight() {
  analogWrite(ENA, leftMotorSpeed);    // Full left motor speed
  analogWrite(ENB, rightMotorSpeed / 2); // Reduce right motor speed
  digitalWrite(motorA1, HIGH);
  digitalWrite(motorA2, LOW);
  digitalWrite(motorB1, LOW);
  digitalWrite(motorB2, HIGH);
}

void stopMotors() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
  digitalWrite(motorA1, LOW);
  digitalWrite(motorA2, LOW);
  digitalWrite(motorB1, LOW);
  digitalWrite(motorB2, LOW);
}

void setup() {
  Serial.begin(115200);

  // Initialize motor pins
  pinMode(motorA1, OUTPUT);
  pinMode(motorA2, OUTPUT);
  pinMode(motorB1, OUTPUT);
  pinMode(motorB2, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  // Initialize Wi-Fi in STA mode
  WiFi.mode(WIFI_STA);

  // Initialize ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  // Register the data receive callback
  esp_now_register_recv_cb(onDataReceived);

  Serial.println("Receiver ready");

  // Manually set the motor speeds (Adjust these values to fix drifting)
  setMotorSpeed(210, 200);  // Left motor slightly faster
}

void loop() {
  // Failsafe: if the hand controller goes quiet for a second
  // (out of range, battery dead), stop instead of driving on.
  if (lastPacketTime > 0 && millis() - lastPacketTime > 1000) {
    stopMotors();
    lastPacketTime = 0;
    Serial.println("Signal lost - motors stopped");
  }
}
