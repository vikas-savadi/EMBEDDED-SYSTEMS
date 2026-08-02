// GPIO pins for LEDs
const int RED_LED = 2;
const int YELLOW_LED = 4;

void setup()
{
    pinMode(RED_LED, OUTPUT);
    pinMode(YELLOW_LED, OUTPUT);
}

void loop()
{
    // Both LEDs ON
    digitalWrite(RED_LED, HIGH);
    digitalWrite(YELLOW_LED, HIGH);
    delay(1000);

    // Only Red LED ON
    digitalWrite(YELLOW_LED, LOW);
    delay(500);

    // Switch to Yellow LED only
    digitalWrite(RED_LED, LOW);
    digitalWrite(YELLOW_LED, HIGH);
    delay(500);

    // Turn both LEDs OFF
    digitalWrite(RED_LED, LOW);
    digitalWrite(YELLOW_LED, LOW);
    delay(1000);
}