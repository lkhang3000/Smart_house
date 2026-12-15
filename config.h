#pragma once
#include <Arduino.h>
// GPIO: keep tested wiring; LED green is newly assigned.
constexpr int TRIG_PIN=26, ECHO_PIN=27, POT_PIN=34, SERVO_PIN=25;
constexpr int LDR_PIN=32, SDI_PIN=18, SCLK_PIN=19, LOAD_PIN=33;
constexpr int BUZZER_PIN=14, LED_PIN=23;
constexpr int LCD_SDA=21, LCD_SCL=22;
#define ENABLE_LCD 0 // Set 1 only after verifying I2C LCD and address.
constexpr int LCD_ADDRESS=0x27;
constexpr bool BUZZER_PASSIVE=false;
constexpr unsigned long TEST_BEEP_MS=1000, OPEN_MS=1000, CLOSE_MS=3000;
constexpr unsigned long ALERT_MS=5000, ALARM_MS=10000;
constexpr unsigned long SAMPLE_MS=100, PUBLISH_MS=500;
constexpr unsigned long CLOSED_PULSE_US=1000, OPEN_PULSE_US=1528;
constexpr char AP_NAME[]="DoorGuard-Setup";
constexpr char AP_PASSWORD[]="DoorSetup12"; // Change for actual deployment.
constexpr char DEFAULT_BROKER[]="192.168.1.3";
constexpr int MQTT_PORT=1883;
constexpr char TOPIC_DISTANCE[]="nhom10/cua/khoang-cach";
constexpr char TOPIC_THRESHOLD[]="nhom10/cua/nguong";
constexpr char TOPIC_PROTECT[]="nhom10/cua/bao-ve/lenh";
constexpr char TOPIC_BUZZER[]="nhom10/cua/coi/lenh";
constexpr char TOPIC_BUZZER_STATUS[]="nhom10/cua/coi/trang-thai";
constexpr char TOPIC_SERVO[]="nhom10/cua/servo/trang-thai";
// New optional topics; existing Node-RED flows must subscribe if needed.
constexpr char TOPIC_PROTECT_STATUS[]="nhom10/cua/bao-ve/trang-thai";
constexpr char TOPIC_ALERT[]="nhom10/cua/canh-bao";
