#include "BluetoothSerial.h"

// Bluetooth Serial object
BluetoothSerial bluetoothLink;

void setup()
{
    // Start USB Serial communication
    Serial.begin(115200);

    // Initialize Bluetooth with device name
    bluetoothLink.begin("ESP32_VID");

    Serial.println("Bluetooth initialized.");
    Serial.println("Pair with device: ESP32_VID");
}

void loop()
{
    // Forward data from USB Serial to Bluetooth
    while (Serial.available() > 0)
    {
        byte serialData = Serial.read();
        bluetoothLink.write(serialData);
    }

    // Forward received Bluetooth data to USB Serial
    while (bluetoothLink.available() > 0)
    {
        byte btData = bluetoothLink.read();
        Serial.write(btData);
    }
}