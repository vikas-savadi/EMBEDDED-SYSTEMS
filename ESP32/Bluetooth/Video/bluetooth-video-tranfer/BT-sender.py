import serial
import time

# Serial communication settings
PORT = "COM5"          # ESP32 USB Serial Port
BAUD = 115200

# Video file to transmit
VIDEO_FILE = "clip.mp4"

# Open serial connection
serialLink = serial.Serial(PORT, BAUD, timeout=2)

# Give ESP32 time to reboot
time.sleep(2)

# Load video into memory
with open(VIDEO_FILE, "rb") as videoFile:
    videoData = videoFile.read()

totalSize = len(videoData)

print(f"Sending {totalSize} bytes ({totalSize / 1024:.1f} KB)...")

# Send file size header (4 bytes)
serialLink.write(totalSize.to_bytes(4, "big"))
time.sleep(0.1)

# Transfer file in packets
packetSize = 512
bytesSent = 0
offset = 0

while offset < totalSize:
    packet = videoData[offset:offset + packetSize]
    serialLink.write(packet)

    offset += packetSize
    bytesSent += len(packet)

    time.sleep(0.01)

    if bytesSent % (packetSize * 50) == 0 or bytesSent == totalSize:
        progress = (bytesSent / totalSize) * 100
        print(f"Progress: {bytesSent}/{totalSize} bytes ({progress:.1f}%)")

print("Video transfer complete.")

serialLink.close()