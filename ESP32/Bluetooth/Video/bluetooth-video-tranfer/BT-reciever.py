import serial

# Bluetooth serial configuration
PORT = "COM7"          # Change to your ESP32 Bluetooth COM port
BAUD = 115200

# File to save the received video
SAVE_PATH = "received_clip.mp4"

# Open Bluetooth serial connection
btSerial = serial.Serial(PORT, BAUD, timeout=5)

# Receive file size (4-byte header)
header = btSerial.read(4)
totalSize = int.from_bytes(header, "big")

print(f"Receiving {totalSize} bytes ({totalSize / 1024:.1f} KB)...")

videoBuffer = bytearray()
packetSize = 4096

while len(videoBuffer) < totalSize:

    remaining = totalSize - len(videoBuffer)
    packet = btSerial.read(min(packetSize, remaining))

    if len(packet) == 0:
        break

    videoBuffer.extend(packet)

    currentSize = len(videoBuffer)

    if currentSize % (packetSize * 10) == 0 or currentSize == totalSize:
        percent = (currentSize / totalSize) * 100
        print(f"Progress: {currentSize}/{totalSize} bytes ({percent:.1f}%)")

# Save the received video
with open(SAVE_PATH, "wb") as outputFile:
    outputFile.write(videoBuffer)

print(f"Transfer finished. Saved {len(videoBuffer)} bytes to '{SAVE_PATH}'.")

btSerial.close()