#include <Wire.h>

// MPU6050 I2C Address
const byte SENSOR_ADDR = 0x68;

// Sensor data variables
int16_t ax, ay, az;
int16_t gx, gy, gz;
int16_t temperature;

void setup()
{
    Serial.begin(115200);

    // Initialize I2C (SDA = GPIO21, SCL = GPIO22)
    Wire.begin(21, 22);

    // Wake up MPU6050
    Wire.beginTransmission(SENSOR_ADDR);
    Wire.write(0x6B);
    Wire.write(0x00);
    Wire.endTransmission();
}

void loop()
{
    // Request accelerometer, temperature and gyroscope data
    Wire.beginTransmission(SENSOR_ADDR);
    Wire.write(0x3B);
    Wire.endTransmission(false);

    Wire.requestFrom(SENSOR_ADDR, 14, true);

    ax = (Wire.read() << 8) | Wire.read();
    ay = (Wire.read() << 8) | Wire.read();
    az = (Wire.read() << 8) | Wire.read();

    temperature = (Wire.read() << 8) | Wire.read();

    gx = (Wire.read() << 8) | Wire.read();
    gy = (Wire.read() << 8) | Wire.read();
    gz = (Wire.read() << 8) | Wire.read();

    Serial.print("Acceleration -> X: ");
    Serial.print(ax);
    Serial.print("  Y: ");
    Serial.print(ay);
    Serial.print("  Z: ");
    Serial.print(az);

    Serial.print(" | Gyroscope -> X: ");
    Serial.print(gx);
    Serial.print("  Y: ");
    Serial.print(gy);
    Serial.print("  Z: ");
    Serial.println(gz);

    delay(500);
}