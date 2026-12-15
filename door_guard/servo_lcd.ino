constexpr int SERVO_PWM_CHANNEL=0, SERVO_PWM_FREQ=50, SERVO_PWM_BITS=16;
#if ENABLE_LCD
LiquidCrystal_I2C lcd(LCD_ADDRESS,16,2);
#endif
String lastLine1,lastLine2;
void servoPulse(unsigned long us) {
  if(!servoReady) return;
  unsigned long duty=us*(1UL<<SERVO_PWM_BITS)/20000UL;
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWrite(SERVO_PIN,duty);
#else
  ledcWrite(SERVO_PWM_CHANNEL,duty);
#endif
}
void servoSetup() {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  servoReady=ledcAttach(SERVO_PIN,SERVO_PWM_FREQ,SERVO_PWM_BITS);
#else
  servoReady=ledcSetup(SERVO_PWM_CHANNEL,SERVO_PWM_FREQ,SERVO_PWM_BITS)>0;
  if(servoReady) ledcAttachPin(SERVO_PIN,SERVO_PWM_CHANNEL);
#endif
  if(!servoReady) Serial.println("ERROR servo PWM attach");
  servoPulse(CLOSED_PULSE_US);
}
void publishDoor() { if(servoReady) publishText(TOPIC_SERVO,doorOpen?"OPEN":"CLOSED",true); }
void setDoor(bool open) {
  if(!servoReady || doorOpen==open) return;
  servoPulse(open?OPEN_PULSE_US:CLOSED_PULSE_US); doorOpen=open;
  publishDoor(); Serial.println(open?"Servo: Mo cua":"Servo: Dong cua");
}
void displaySetup() {
#if ENABLE_LCD
  Wire.begin(LCD_SDA,LCD_SCL); lcd.init(); lcd.backlight();
#endif
}
void displayMessage(const char* l1,const char* l2) {
  if(lastLine1==l1 && lastLine2==l2) return;
  lastLine1=l1; lastLine2=l2;
#if ENABLE_LCD
  lcd.clear(); lcd.setCursor(0,0); lcd.print(lastLine1.substring(0,16));
  lcd.setCursor(0,1); lcd.print(lastLine2.substring(0,16));
#endif
  Serial.printf("LCD: %s | %s\n",l1,l2);
}
