#include <WiFi.h>

// WiFi credentials
const char* WIFI_NAME = "Vivo V27";
const char* WIFI_PASS = "qpalzm1029";

// Create web server on port 80
WiFiServer webServer(80);

// LED GPIO
const int LED_PIN = 4;

void setup()
{
    Serial.begin(115200);

    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, LOW);

    WiFi.begin(WIFI_NAME, WIFI_PASS);

    Serial.print("Connecting");

    while (WiFi.status() != WL_CONNECTED)
    {
        Serial.print(".");
        delay(500);
    }

    Serial.println();
    Serial.println("Connected to WiFi");
    Serial.print("ESP32 IP: ");
    Serial.println(WiFi.localIP());

    webServer.begin();
}

void loop()
{
    WiFiClient user = webServer.available();

    if (!user)
        return;

    String data = user.readStringUntil('\r');
    user.flush();

    if (data.indexOf("/LED=ON") >= 0)
    {
        digitalWrite(LED_PIN, HIGH);
    }
    else if (data.indexOf("/LED=OFF") >= 0)
    {
        digitalWrite(LED_PIN, LOW);
    }

    user.println("HTTP/1.1 200 OK");
    user.println("Content-Type: text/html");
    user.println();

    user.println("<!DOCTYPE html>");
    user.println("<html>");
    user.println("<head><title>ESP32 Control</title></head>");
    user.println("<body>");
    user.println("<h2>ESP32 LED Control</h2>");
    user.println("<a href=\"/LED=ON\"><button>Turn ON</button></a>");
    user.println("<br><br>");
    user.println("<a href=\"/LED=OFF\"><button>Turn OFF</button></a>");
    user.println("</body>");
    user.println("</html>");

    user.println();

    delay(1);
    user.stop();
}