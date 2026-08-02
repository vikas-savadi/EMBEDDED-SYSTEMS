import serial
import time

# Serial communication settings
PORT = "COM5"          # Change to your ESP32 USB port
BAUD = 115200

# Image file to transmit
FILE_NAME = "photo.jpg"

# Open serial connection
connection = serial.Serial(PORT, BAUD, timeout=2)

# Wait for ESP32 to restart
time.sleep(2)

# Read image file
with open(FILE_NAME, "rb") as imageFile:
    data = imageFile.read()

totalBytes = len(data)
print(f"Image size: {totalBytes} bytes")

# Send image size (4-byte header)
connection.write(totalBytes.to_bytes(4, "big"))
time.sleep(0.1)

# Send image in packets
packetSize = 512
position = 0

while position < totalBytes:
    packet = data[position:position + packetSize]
    connection.write(packet)

    position += packetSize
    time.sleep(0.01)

print("Transfer completed.")

connection.close()