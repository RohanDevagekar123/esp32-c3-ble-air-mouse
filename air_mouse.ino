// Credits - Hackster.io

#include <Wire.h>
#include <HijelHID_BLEMouse.h>

#define MPU_ADDR 0x68
#define LEFT_BTN 10
#define RIGHT_BTN 2

#define MOUSE_LEFT MouseButton::Left
#define MOUSE_RIGHT MouseButton::Right

HijelBLEMouse mouse("MPU_Mouse", "Hijel");

int16_t gx, gy, gz;

float smoothed_dx = 0;
float smoothed_dy = 0;

bool lastLeftPressed = false;
bool lastRightPressed = false;

unsigned long lastPrint = 0;

void setup() {
    Serial.begin(115200);
    delay(500);

    Wire.begin(8, 9);
    Wire.setClock(100000);

    pinMode(LEFT_BTN, INPUT_PULLUP);
    pinMode(RIGHT_BTN, INPUT_PULLUP);

    // Wake up MPU-6050
    Wire.beginTransmission(MPU_ADDR);
    Wire.write(0x6B);
    Wire.write(0);
    Wire.endTransmission(true);

    mouse.setBatteryLevel(100);
    mouse.begin();

    Serial.println("INIT DONE");
}

void loop() {
    if (!mouse.isPaired()) {
        if (millis() - lastPrint > 1000) {
            Serial.println("BLE NOT PAIRED");
            lastPrint = millis();
        }
        delay(100);
        return;
    }

    bool leftPressed = (digitalRead(LEFT_BTN) == LOW);
    bool rightPressed = (digitalRead(RIGHT_BTN) == LOW);

    if (leftPressed != lastLeftPressed) {
        if (leftPressed) mouse.press(MOUSE_LEFT);
        else mouse.release(MOUSE_LEFT);
        lastLeftPressed = leftPressed;
    }

    if (rightPressed != lastRightPressed) {
        if (rightPressed) mouse.press(MOUSE_RIGHT);
        else mouse.release(MOUSE_RIGHT);
        lastRightPressed = rightPressed;
    }

    Wire.beginTransmission(MPU_ADDR);
    Wire.write(0x43);
    Wire.endTransmission(true);
    Wire.requestFrom(MPU_ADDR, 6);

    if (Wire.available() == 6) {
        gx = (int16_t)(Wire.read() << 8 | Wire.read());
        gy = (int16_t)(Wire.read() << 8 | Wire.read());
        gz = (int16_t)(Wire.read() << 8 | Wire.read());
    } else {
        Serial.println("MPU READ ERROR");
        delay(50);
        return;
    }

    float sensitivity = 0.0008;

    float dx = -gy * sensitivity;
    float dy = -gx * sensitivity;

    if (fabs(dx) < 0.5) dx = 0;
    if (fabs(dy) < 0.5) dy = 0;

    smoothed_dx = smoothed_dx * 0.7 + dx * 0.3;
    smoothed_dy = smoothed_dy * 0.7 + dy * 0.3;

    int move_x = constrain((int)smoothed_dx, -20, 20);
    int move_y = constrain((int)smoothed_dy, -20, 20);

    if (move_x != 0 || move_y != 0) {
        mouse.move(move_x, move_y);
    }

    if (millis() - lastPrint > 200) {
        Serial.print("GX: "); Serial.print(gx);
        Serial.print(" GY: "); Serial.print(gy);
        Serial.print(" DX: "); Serial.print(dx);
        Serial.print(" DY: "); Serial.print(dy);
        Serial.print(" MX: "); Serial.print(move_x);
        Serial.print(" MY: "); Serial.print(move_y);
        Serial.print(" L: "); Serial.print(leftPressed);
        Serial.print(" R: "); Serial.println(rightPressed);

        lastPrint = millis();
    }

    delay(6);
}
