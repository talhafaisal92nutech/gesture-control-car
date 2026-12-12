# Gesture Control Car

A robot car you drive by tilting your hand. One ESP32 worn on the hand reads an MPU6050 gyro/accelerometer and sends pitch and roll over ESP-NOW; a second ESP32 on the car receives the angles and drives four DC motors through an L298N driver.

No Wi-Fi router needed — ESP-NOW talks board to board, so the response feels instant.

## How it works

- **Transmitter** (`transmitter/transmitter.ino`) — ESP32 + MPU6050 on I2C. Reads pitch/roll and sends them to the car's MAC address.
- **Receiver** (`receiver/receiver.ino`) — ESP32 on the car. Tilting forward/back sets speed, tilting left/right sets turning. Motors on GPIO 32/33 (left) and 25/26 (right), PWM speed on 27 and 14.
- **tools/get-mac-address.ino** — run this on the receiver first to print its MAC address, then put that address in the transmitter code.

## Wiring

![Transmitter wiring](images/transmitter-wiring.png)
![Receiver wiring](images/receiver-wiring.png)

The full write-up is in `project-report.docx`.

## Author

Muhammad Talha — Computer Engineering, NUTECH Islamabad.
