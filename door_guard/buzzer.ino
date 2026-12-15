// Separate manual and protection alarms: test/off cannot silently cancel security alarm.
bool manualOn=false, manualTimed=false, alarmOn=false, outputOn=false;
unsigned long manualOffAt=0;
void applyBuzzer() {
  bool desired=manualOn||alarmOn;
  if(desired==outputOn) return;
  outputOn=desired;
  if(BUZZER_PASSIVE) {if(desired) tone(BUZZER_PIN,2000); else noTone(BUZZER_PIN);}
  else digitalWrite(BUZZER_PIN,desired?HIGH:LOW);
}
void reportBuzzer() {publishText(TOPIC_BUZZER_STATUS,alarmOn?"ON":(manualOn?(manualTimed?"TEST":"ON"):"TAT"));}
void buzzerSetup() {pinMode(BUZZER_PIN,OUTPUT); digitalWrite(BUZZER_PIN,LOW);}
void buzzerCommand(const String& msg) {
  if(msg=="test") {manualOn=true; manualTimed=true; manualOffAt=millis()+TEST_BEEP_MS;}
  else if(msg=="on") {manualOn=true; manualTimed=false;}
  else if(msg=="off") {manualOn=false; manualTimed=false;}
  else return;
  applyBuzzer(); reportBuzzer();
}
void setAlarm(bool on) {if(alarmOn==on)return; alarmOn=on; applyBuzzer(); reportBuzzer();}
void buzzerLoop() {
  if(manualOn && manualTimed && (long)(millis()-manualOffAt)>=0) {
    manualOn=false; manualTimed=false; applyBuzzer(); reportBuzzer();
  }
}
