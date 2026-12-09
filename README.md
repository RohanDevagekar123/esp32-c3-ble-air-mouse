# ESP32-C3 Wireless BLE Air Mouse

A wireless Bluetooth Low Energy (BLE) air mouse built with an ESP32-C3 SuperMini and an MPU-6050 gyroscope/accelerometer. Tilting and moving the sensor controls the cursor in real time, with physical push buttons for left and right clicks.

## Hardware Components
* ESP32-C3 SuperMini
* MPU-6050 (6-axis Gyroscope + Accelerometer)
* 2x Tactile Push Buttons (Left & Right Click)
* Breadboard and Jumper Wires

## Pinout Connections
| Component | Pin | ESP32-C3 GPIO |
| :--- | :--- | :--- |
| **MPU-6050** | VCC | 3.3V |
| **MPU-6050** | GND | GND |
| **MPU-6050** | SDA | GPIO 8 |
| **MPU-6050** | SCL | GPIO 9 |
| **Left Click Button** | Signal | GPIO 10 (and GND) |
| **Right Click Button** | Signal | GPIO 2 (and GND) |

## Libraries Used
* `HijelHID_BLEMouse` (or your exact BLE Mouse library)
* `NimBLE-Arduino`
* `Wire.h` (Built-in I2C library)

## How to Run
1. Install the ESP32 board package and the required libraries in Arduino IDE.
2. Select **ESP32C3 Dev Module** and your active COM port.
3. Upload the `.ino` sketch to the board.
4. Pair your laptop or PC with the Bluetooth device named **MPU_Mouse**.

## Circuit Setup
![Circuit Setup](circuit_connection.jpeg)
