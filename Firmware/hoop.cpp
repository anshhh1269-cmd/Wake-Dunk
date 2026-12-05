#include <ESP8266WiFi.h>
#include <WiFiUdp.h>


const char* WIFI_NAME = "WIFI_NAME";
const char* WIFI_PASSWORD = "WIFI_PASSWORD";

# define SENSOR_PIN D5
WiFiUDP udp;
const int UDP_PORT = 4210;
const char* HOOP_MESSAGE = "SHOT_IN";  // same message that is expected to be given to the touch controller
unsigned long lastShotTime= 0; // so this shows the last time a shot message was sent; we keep it as zero for initial

void connectWiFi() {
    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_NAME, WIFI_PASSWORD);
    while (WiFi.status() != WL_CONNECTED) {
        delay(300);
    }

}

// okay so after connecting to WIFI the next void should be sending the hoop message to the touchscreen controller

void sendHoopMessage() {
    udp.beginPacket (
        IPAddress(255,255,255,255),
        UDP_PORT

    );
    udp.write(HOOP_MESSAGE); // sends the message 

    udp.endPacket; // ends the message 
}

void setup() {
    Serial.begin(115200);
    pinMode(SENSOR_PIN, INPUT_PULLUP);
    connectWiFi();
    udp.begin(4211) // now I thought that this had to be same as the touch controller's udp port which was 4210 but idk mixed opinions about it being different; might change later

}

void loop() {
    if (digitalRead(SENSOR_PIN) == LOW) { 
         // now when the IR sensor goes to Low then only the shot is made
         if (millis() - lastShotTime > 2000) { // it only sends the message when atleast 2000 ms has been passed since the last short, to avoid spamming messages from the hoop to the touch controller

            sendHoopMessage();
            millis() = lastShotTime(); // stores the current time the shot was made so that the the if loop on top could work again and again
         }

    }
    delay(12);

}
// this waits until the next iteration; so delay(12) is used 
