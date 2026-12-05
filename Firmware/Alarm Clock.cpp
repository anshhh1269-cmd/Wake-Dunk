#include <Arduino.h>
#include <Arduino_GFX_Library.h>
#include <Wire.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <Preferences.h>  // this is for the settings to survive even after slight power-off
#include <WiFiUdp.h> // to let the alarm clock know that the shot was made in the hoop
#include <time.h>
#include <Adafruit_NeoPixel.h>
#include "FS.h"
#include "LittleFS.h" // finds the MP3 file and plays it when the alarm goes off
#include "Audio.h"

Audio audio; 

const char* WIFI_NAME = "WIFI_NAME"; //replace with your WiFi name
const char* WIFI_PASSWORD = "WIFI_PASSWORD"; //replace with your WiFi password

// DISPLAY SETTINGS

#define SCREEN_WIDTH 480
#define SCREEN_HEIGHT 272

Arduino_DataBus *bus = new Arduino_ESP32SPI(45,47,21,48,40,39); // comms b/w the ESP32 and the LCD
Arduino_GFX *gfx = new Arduino_NV3041A(bus, GFX_NOT_DEFINED, 0, true); // after this gfx becomes the object to draw text and graphic on the screen 

#define TOUCH_SDA 8
#define TOUCH_SCL 4
#define TOUCH_ADDRESS 0*5D //I2C address of the touch controller for the GT911; confirmed in the listing
#define BUTTON_SNOOZE 17 // now this is subject to change cause the function of the switches may not remain the same
#define BUTTON_ALARMSETTINGS 18
#define LED_PIN 16
#define LED_COUNT 12 // subject to change depends on after the 3d printing of the hole where the LED will go

Adafruit_NeoPixel leds(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800); // STANDARD for the rgb led, neogrb is for the color

#define I2S_PORT I2S_NUM_0 //esp32 has I2S hardware which is used to transmit audio data
#define SPEAKER_BCLK 42
#define SPEAKER_LRCK 2 //now this is for the synchronization of the data; still learning this
#define SPEAKER_DATA 41 //subject to change cause it depends on the actual screen for the listing

// get info from the hoop

WiFiUDP udp;
const int UDP_PORT = 4210; //this is the port where the alarm clock will listen for a signal from the hoop's ESP
const char* HOOP_MESSAGE = "SHOT_IN"; //this is the expected message from the hoop when the shot is made during the alarm

// to save the alarm throughout the night

Preferences settings;
int alarmHour = 7; // this is just the default alarm hour, it can be changed by the user through the switches or the touchscreen 
int alarmMinute = 0;
bool alarmEnabled = true;
bool alarmRinging = false; //initially it is false but obiviously it can be changed by the user when they set it through the switches or the touchscreen controller
bool alarmalreadyTriggered = false; // doesn't repeat a lot of times
unsigned long snoozeuntil= 0; // unsigned long is for a large positive number but right now the zero means that snooze is inactive cause there is no snooze subject to change tho

uint16_t touchX = 0; // touch coordinates horizontal
uint16_t touchY = 0; // touch coordinates vertical

bool oldSnoozeState = HIGH; previous state of the button 
bool oldAlarmSettingsState = HIGH; 

// display text

void drawText(int x, int y, int size, uint16_t color, const String & text) {
    gfx->setCursor(x,y);
    gfx->serTextSize(size);
    gfx->setTextColor(color);
    gfx->print(text);

}

// home screen display

void drawHome() {
    gfx->fillScreen(BLACK);
    struct tm now; // this creates a structure called now which can hole the CURRENT time and date
    if (getLocalTime(&now)) {
        char timeText[20]; // to hold formatted time
        char dateText [30]; 
        strftime(timeText, sizeof(timeText), "%H:%M", &now);
        strftime(dateText, sizeof(dateText), "%A, %d, %B", &now);
        drawText(100,35,4,WHITE, timeText);
        drawText(100,85,2,WHITE, dateText);

    


    }

    drawText(30,145,2,WHITE,"Alarm: " + String(alarmHour) + ":" + (alarmMinute <10 ? "0" : "") + String(alarmMinute)); //this question makes sure that if the minute is less than 10 it shows as 7:05 instead of 7:5
    drawText(30,185,2,WHITE,alarmEnabled ? "Alarm ON" : "Alarm OFF"); // now basically here if the alarm is set it would show that alarm is on if not then alarm is off
    drawText(15, 235, 1, WHITE,
             "-H    +H   -M   +M  ON/OFF");



}

void drawringingscreen () {
    gfx->fillScreen(RED);
    drawText(100,50,4,WHITE, "IT'S DONE BRO!");
    drawText(65,120,2,WHITE,"Don't be a lazy ass, and hit a buzzer beater shot");

}/**/

void savealarmSettings () {
    settings.begin("alarm", false); // this opens a storage space called alarm and fales means read/write mode
    settings.putInt("hour", alarmHour);
    settings.putInt("minute", alarmMinute);
    settings.putBool("enabled", alarmEnabled);
    settings.end();
}

void loadpreviousSavedSettings() {
    settings.begin("alarm", true); // why is this read only? because the settings were already saved before and this is just reading them again
    alarmHour = settings.getInt("hour");
    alarmMinute = settings.getInt("minute");
    alarmEnabled = settings.getBool("enabled", true); //if the settings aren't saved then it's default is enabled
    settings.end();

}

// connecting Wifi ( got a little help from websites on how to do sooo yeah this part of WiFi isn't entirely my code)

void connectWiFi (){

    WiFi.mode(WIFI_STA); // now this is to make sure that ESP32 doesn't make it's own network but connects to an exisiting one
    WiFi.begin(WIFI_NAME, WIFI_PASSWORD);
    while (WiFi.status() != WL_CONNECTED) {
        delay(300);
    }
    configTime(7*3600,0, "pool.ntp.org", "time.google.com"); // these are basically the time servers that the time will be taken from the internet and 7*3600 is basically the timezone I think

}

// LED TIME

void ledsOn() {
    for (int i=0; i < LED_COUNT; i++) {
        
        // now basically it starts at zero and continues to loop till 12 because that is the maximum LED count for our alarm clock and it increases by one after each iteration
        leds.setPixelColor(i, leds.Color(255,0,0)); // color of LED which is red right now but I think I will integrate later where the user can control the LED color in an interactive touch screen from the controller



    }

leds.show();
}

void ledsoff() {
    leds.clear(); // this makes it black or i think basically off
    leds.show();

}

// speaker setups (still learning this so mostly isn't my code but i havent copied it)

// avoiding all that beep and I2S thingy because it was a bit complicated and I am going to be using just an mp3 file to play as the sound through the speaker

// speaker setup

void speakersetup () {
    audio.setPinout(SPEAKER_BCLK, SPEAKER_LRCK, SPEAKER_DATA);
    audio.setVolume(20);
}

void audio_eof_mp3(const char * info) {
    if (alarmRinging) {
        audio.connecttoFS(LittleFS, "/alarmring.mp3");
    }
}

// alarm starting

void startAlarm() {
    alarmRinging = true;
    alarmalreadyTriggered = true;
    ledsOn();
    audio.connecttoFS(LittleFS, "/alarmring.mp3");
    drawringingscreen();

}

void stopalarm() {
    alarmRinging= false;
    ledsoff();
    audio.stopSong();
    drawHome();
}

// okay now we gotta check when the alarm should ring we already did what it should do when it starts and stops

void checkalarm() {
    struct tm now; // gotta store the current time 
    if (!getLocaltime(&now)) {
        // now if it cant get the current time then it just doesnt do anything 
        return;
    }
    if (now.tm_hour != alarmHour || now.tm_min != alarmMinute) {
        alarmalreadyTriggered = false; 

    }

    if (now.tm_hour == alarmHour && now.tm_min == alarmMinute && alarmEnabled && !alarmalreadyTriggered) {
        startAlarm();
    }
}

// HOOP MESSAGESSS

void checkHoop () {

    int packetSize = udp.parsePacket(); // aight so we are using udp packets to and from the alarm clock and the hoop; so this basically checks if a packet has been read by the alarm clock and if yes then it returns it's size
    if packetSize >0 {
        char message [80];
        int length = udp.read(message, sizeof (message) -1 );
        message[length] = '\0'; // soo still learning these two lines but i understood that this is for the program to understand the ending of the text from the hoop
        if (String(message) == HOOP_MESSAGE && alarmRinging) {
            stopalarm();
        }
       
    

    }

}

// this part of the code is basically for registering the touch of the touchscreen; i haven't decided what options be there on the touchscreen to touch by the user so this is still generic

bool readTouch () {
    Wire.beginTransmission(TOUCH_ADDRESS);
    Wire.write(0x81);
    Wire.write(0x4E); 
    Wire.endTransmission(false); 
    Wire.requestFrom(TOUCH_ADDRESS, 1);  // now the esp32 is requesting what is inside; touch_address is basically to check which device it is and 1 is for the number of bytes
    if (Wire.available() == 0) {
        return false; // now this checks how many bytes are going to be read from the touchscreen so if zero bytes are arrived the function stops

    }
    byte status = Wire.read(); // this stores the byte in the storage named "status"
    bool touched = status & 0x80; // okay so it checks the highest bit (bit 7 ig); and if it's 1 then it means it has been touched otherwise it would return false

    if (touched) {
        Wire.beginTransmission(TOUCH_ADDRESS);
        Wire.write(0x81);
        Wire.write(0x4E);
        Wire.write(0);
        Wire.endTransmission();
    }
    return touched;
}
    
void TouchControls () {
    if (readTouch()) {
        // okay so here I will later add what the touchscreen will have like buttons on the touchscreen itself 
    }
}

void setup () {
    Serial.begin(115200);
    pinMode(BUTTON_SNOOZE, INPUT_PULLUP);
    pinMode(BUTTON_ALARMSETTINGS, INPUT_PULLUP);
    gfx->begin();
    gfx->fillScreen(BLACK);
    ledsOn();
    ledsoff();
    Wire.begin(TOCUCH_SDA, TOUCH_SCL);
    speakersetup();
    LittleFS.begin(true);
    connectWiFi();
    udp.begin(UDP_PORT);
    drawHome();

}

// aight now is the last loop this is the main loop

void loop () {
    checkalarm();
    checkHoop();
    TouchControls();

    if (alarmRinging) {
        audio.loop();   // okay so this plays the MP3 sound through the 40mm speaker if alarmRinging is true
    } else {
        static unsigned long lastUpdate =0; // now this allows the esp to rememeber the time
        if (millis() - lastUpdate >=500) { 
             // now this checks whether half a second has passed since that last update
             lastUpdate = millis(); // now storesthe current time when the alarm rang to the lastUpdate store so the loop on top could work again checking the time b/w the last and the current 
             drawHome();

        }
    }

}
