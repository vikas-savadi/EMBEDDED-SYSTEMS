#include "BluetoothSerial.h"

// Create Bluetooth Serial object
BluetoothSerial BTSerial;

void setup()
{
    // Initialize USB serial communication
    Serial.begin(115200);

    // Start Bluetooth with device name
    BTSerial.begin("ESP32_IMG");

    Serial.println("Bluetooth device is ready.");
    Serial.println("Pair with: ESP32_IMG");
}

void loop()
{
    // Transfer data from USB Serial to Bluetooth
    while (Serial.available() > 0)
    {
        byte dataByte = Serial.read();
        BTSerial.write(dataByte);
    }

    // Transfer data from Bluetooth back to USB Serial
    while (BTSerial.available() > 0)
    {
        byte dataByte = BTSerial.read();
        Serial.write(dataByte);
    }
}