bool nearTracking=false, farTracking=false, alertSent=false;
unsigned long nearSince=0, farSince=0, previousSampleAt=0;
void clearTracking() {nearTracking=false; farTracking=false; alertSent=false; setAlarm(false);}
void setProtection(bool on) {
  if(protection!=on) {protection=on; clearTracking();}
  digitalWrite(LED_PIN,on?HIGH:LOW);
  if(on) setDoor(false);
  publishText(TOPIC_PROTECT_STATUS,on?"true":"false",true);
}
void doorLogicLoop(bool fresh) {
  if(!fresh) return;
  unsigned long now=millis();
  // Do not count a long sampling interruption as continuous detection.
  if(previousSampleAt && now-previousSampleAt>400) clearTracking();
  previousSampleAt=now;
  if(protection) setDoor(false);
  if(distanceCm<=0) {
    clearTracking(); displayMessage(protection?"Protection ON":"Normal mode","No echo"); return;
  }
  bool near=distanceCm<=thresholdCm;
  if(near) {
    farTracking=false;
    if(!nearTracking) {nearTracking=true; nearSince=now;}
  } else {
    nearTracking=false; alertSent=false; setAlarm(false);
    if(!farTracking) {farTracking=true; farSince=now;}
  }
  if(!protection) {
    if(nearTracking && now-nearSince>=OPEN_MS) setDoor(true);
    if(farTracking && now-farSince>=CLOSE_MS) setDoor(false);
    displayMessage(doorOpen?"Welcome":"Normal mode",doorOpen?"Door open":"Door closed");
    return;
  }
  unsigned long elapsed=nearTracking?now-nearSince:0;
  if(nearTracking && elapsed>=ALERT_MS) {
    if(!alertSent && mqtt.connected()) {alertSent=mqtt.publish(TOPIC_ALERT,"NEAR_5S");}
    if(elapsed>=ALARM_MS) {setAlarm(true); displayMessage("ALARM!","Door locked");}
    else {char line[17]; snprintf(line,sizeof(line),"Coi keu sau %lus",(ALARM_MS-elapsed+999)/1000); displayMessage("Canh bao",line);}
  } else displayMessage("Protection ON","Door locked");
}
