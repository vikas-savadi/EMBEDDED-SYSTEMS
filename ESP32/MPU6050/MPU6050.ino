#include <Wire.h>
#include <MPU6050.h>

MPU6050 mpu;

int16_t ax, ay, az;

void setup() {
  Serial.begin(115200);
  Wire.begin(21,22);

  mpu.initialize();
}

void loop() {

  mpu.getAcceleration(&ax, &ay, &az);

  float x = ax / 16384.0;
  float y = ay / 16384.0;
  float z = az / 16384.0;

  Serial.print("X: "); Serial.print(x);
  Serial.print("  Y: "); Serial.print(y);
  Serial.print("  Z: "); Serial.println(z);

  if (x > 0.35) Serial.println("Tilt Right");
  if (x < -0.35) Serial.println("Tilt Left");

  if (y > 0.35) Serial.println("Tilt Forward");
  if (y < -0.35) Serial.println("Tilt Backward");
  Serial.println("------------------");
  delay(100);
}
