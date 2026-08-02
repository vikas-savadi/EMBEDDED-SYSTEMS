#include <Wire.h>

// MPU6050 I2C Address
const byte IMU_ADDRESS = 0x68;

// Accelerometer constants
const float ACC_SCALE = 16384.0f;      // ±2g sensitivity
const float G = 9.81f;                 // Gravity (m/s²)

// Raw sensor values
int16_t xRaw, yRaw, zRaw;

// Converted acceleration values
float xAcc, yAcc, zAcc;

// Estimated velocity
float xVel = 0.0f;
float yVel = 0.0f;
float zVel = 0.0f;

// Timing variable
unsigned long previousMillis;

void setup()
{
    Serial.begin(115200);
    Wire.begin(21, 22);

    // Wake up MPU6050
    Wire.beginTransmission(IMU_ADDRESS);
    Wire.write(0x6B);
    Wire.write(0x00);
    Wire.endTransmission();

    previousMillis = millis();
}

void loop()
{
    // Read accelerometer registers
    Wire.beginTransmission(IMU_ADDRESS);
    Wire.write(0x3B);
    Wire.endTransmission(false);

    Wire.requestFrom(IMU_ADDRESS, 6, true);

    xRaw = (Wire.read() << 8) | Wire.read();
    yRaw = (Wire.read() << 8) | Wire.read();
    zRaw = (Wire.read() << 8) | Wire.read();

    // Convert raw readings into acceleration (m/s²)
    xAcc = (xRaw / ACC_SCALE) * G;
    yAcc = (yRaw / ACC_SCALE) * G;
    zAcc = ((zRaw / ACC_SCALE) * G) - G;    // Remove gravity component

    // Calculate elapsed time
    unsigned long currentMillis = millis();
    float deltaTime = (currentMillis - previousMillis) / 1000.0f;
    previousMillis = currentMillis;

    // Estimate velocity using integration
    xVel += xAcc * deltaTime;
    yVel += yAcc * deltaTime;
    zVel += zAcc * deltaTime;

    // Display acceleration
    Serial.print("Acceleration (m/s^2) -> X: ");
    Serial.print(xAcc, 3);
    Serial.print("  Y: ");
    Serial.print(yAcc, 3);
    Serial.print("  Z: ");
    Serial.print(zAcc, 3);

    // Display velocity
    Serial.print(" | Velocity (m/s) -> X: ");
    Serial.print(xVel, 3);
    Serial.print("  Y: ");
    Serial.print(yVel, 3);
    Serial.print("  Z: ");
    Serial.println(zVel, 3);

    delay(100);
}