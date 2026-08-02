import serial

# Bluetooth serial settings
PORT_NAME = "COM7"      # Change to your ESP32 Bluetooth COM port
BAUD = 115200

# Output image file
SAVE_FILE = "received_photo.jpg"

# Open Bluetooth serial connection
btConnection = serial.Serial(PORT_NAME, BAUD, timeout=5)

# Read image size (4-byte header)
header = btConnection.read(4)
imageSize = int.from_bytes(header, "big")

print(f"Receiving {imageSize} bytes...")

# Receive image data
imageData = bytearray()

while len(imageData) < imageSize:
    remaining = imageSize - len(imageData)
    packet = btConnection.read(remaining)

    if len(packet) == 0:
        break

    imageData.extend(packet)

# Save received image
with open(SAVE_FILE, "wb") as outputFile:
    outputFile.write(imageData)

print(f"Saved {len(imageData)} bytes to '{SAVE_FILE}'")

btConnection.close()