void sensorsSetup() {
  pinMode(TRIG_PIN,OUTPUT); digitalWrite(TRIG_PIN,LOW);
  pinMode(ECHO_PIN,INPUT); pinMode(POT_PIN,INPUT); analogReadResolution(12);
}
float readDistanceCm() {
  digitalWrite(TRIG_PIN,LOW); delayMicroseconds(2);
  digitalWrite(TRIG_PIN,HIGH); delayMicroseconds(10); digitalWrite(TRIG_PIN,LOW);
  unsigned long us=pulseIn(ECHO_PIN,HIGH,30000);
  float d=us*0.0343f/2.0f;
  return (us && d>=3.0f && d<=400.0f)?d:-1.0f;
}
bool sensorsLoop() {
  if(millis()-sampleAt<SAMPLE_MS) return false;
  sampleAt=millis();
  long sum=0; for(int i=0;i<10;i++) sum+=analogRead(POT_PIN);
  thresholdCm=map(sum/10,0,4095,10,100);
  distanceCm=readDistanceCm(); return true;
}
void publishSensors() {
  if(!mqtt.connected() || millis()-lastPublished<PUBLISH_MS) return;
  lastPublished=millis();
  if(lastThreshold<0 || abs(thresholdCm-lastThreshold)>=2) {
    if(mqtt.publish(TOPIC_THRESHOLD,String(thresholdCm).c_str())) lastThreshold=thresholdCm;
  }
  if(distanceCm>0) publishText(TOPIC_DISTANCE,String(distanceCm,1).c_str());
  Serial.printf("KC: %.1f cm | Nguong: %d cm | Bao ve: %s\n",distanceCm,thresholdCm,protection?"BAT":"TAT");
}
