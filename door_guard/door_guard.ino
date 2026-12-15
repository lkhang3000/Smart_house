#include "config.h"
#include <WiFi.h>
#include <PubSubClient.h>
#include <WiFiManager.h>
#include <Preferences.h>
#include <esp_arduino_version.h>
#if ENABLE_LCD
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#endif

WiFiClient wifiClient;
PubSubClient mqtt(wifiClient);
WiFiManager wm;
Preferences prefs;
bool protection=false, doorOpen=false, servoReady=false;
float distanceCm=-1;
int thresholdCm=10;
unsigned long sampleAt=0, lastPublished=0;
int lastThreshold=-1;
// Explicit prototypes for cross-tab calls.
void networkSetup(); void networkLoop(); void mqttCallback(char*, byte*, unsigned int);
void sensorsSetup(); bool sensorsLoop(); void publishSensors();
void servoSetup(); void setDoor(bool open); void publishDoor();
void displaySetup(); void displayMessage(const char*, const char*);
void ldrSetup(); void ldrLoop();
void buzzerSetup(); void buzzerLoop(); void buzzerCommand(const String&);
void setAlarm(bool); void setProtection(bool); void doorLogicLoop(bool);
void publishText(const char*, const char*, bool retain=false);

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT); digitalWrite(LED_PIN, LOW);
  sensorsSetup(); servoSetup(); displaySetup(); ldrSetup(); buzzerSetup();
  displayMessage("WiFi setup", "DoorGuard");
  networkSetup();
  displayMessage("Normal mode", "");
}
void loop() {
  bool fresh=sensorsLoop();
  doorLogicLoop(fresh);
  buzzerLoop(); ldrLoop();
  networkLoop();
  publishSensors();
}
