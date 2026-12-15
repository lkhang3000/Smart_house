// WiFiManager owns WiFi credentials. Preferences stores broker IPv4 separately.
char brokerHost[16]={0};
bool configSaved=false;
unsigned long mqttRetryAt=0;
bool wifiWasUp=false;
String serialCommand;
void publishText(const char* topic, const char* value, bool retain) {
  if(mqtt.connected()) mqtt.publish(topic,value,retain);
}
void networkSetup() {
  prefs.begin("door-guard", false);
  snprintf(brokerHost,sizeof(brokerHost),"%s",DEFAULT_BROKER);
  String saved=prefs.getString("broker", DEFAULT_BROKER);
  IPAddress ip;
  if(ip.fromString(saved.c_str())) saved.toCharArray(brokerHost,sizeof(brokerHost));
  bool force=prefs.getBool("portal",false);
  prefs.putBool("portal",false);
  WiFi.mode(WIFI_STA);
  static WiFiManagerParameter brokerParam("broker", "MQTT Broker IPv4 (laptop)", brokerHost, 15);
  wm.addParameter(&brokerParam);
  wm.setSaveConfigCallback([](){configSaved=true;});
  wm.setConnectTimeout(15);
  wm.setConfigPortalTimeout(180);
  Serial.println("WiFiManager: autoConnect; portal DoorGuard-Setup if needed");
  bool ok=force ? wm.startConfigPortal(AP_NAME,AP_PASSWORD) : wm.autoConnect(AP_NAME,AP_PASSWORD);
  if(ok && configSaved) {
    IPAddress candidate;
    if(candidate.fromString(brokerParam.getValue())) {
      snprintf(brokerHost,sizeof(brokerHost),"%s",brokerParam.getValue());
      prefs.putString("broker",brokerHost);
    } else Serial.println("Invalid broker IPv4; keep old address. Send CONFIG to retry.");
  }
  // Portal is opened at boot, or by CONFIG followed by a reboot.
  WiFi.setAutoReconnect(true);
  mqtt.setServer(brokerHost,MQTT_PORT);
  mqtt.setCallback(mqttCallback);
  mqtt.setSocketTimeout(1);
  Serial.printf("Broker: %s:%d\n",brokerHost,MQTT_PORT);
  Serial.println("Serial command CONFIG: reboot and open WiFi setup portal.");
  if(!ok) Serial.println("Portal timed out/failed. Local control continues; send CONFIG or reset to retry.");
}
void mqttCallback(char* topic, byte* payload, unsigned int length) {
  String msg;
  for(unsigned int i=0;i<length;i++) msg+=(char)payload[i];
  msg.trim(); msg.toLowerCase();
  Serial.printf("Nhan [%s]: %s\n",topic,msg.c_str());
  if(strcmp(topic,TOPIC_PROTECT)==0) {
    if(msg=="true" || msg=="1" || msg=="on") setProtection(true);
    else if(msg=="false" || msg=="0" || msg=="off") setProtection(false);
  } else if(strcmp(topic,TOPIC_BUZZER)==0) buzzerCommand(msg);
}
void networkLoop() {
  while(Serial.available()) {
    char c=(char)Serial.read();
    if(c=='\r'||c=='\n') {
      serialCommand.trim(); serialCommand.toUpperCase();
      if(serialCommand=="CONFIG") {
        setProtection(true); buzzerCommand(String("off"));
        prefs.putBool("portal",true); delay(50); ESP.restart();
      }
      serialCommand="";
    } else if(serialCommand.length()<40) serialCommand+=c;
  }
  if(WiFi.status()!=WL_CONNECTED) {
    if(wifiWasUp) {wifiWasUp=false; mqtt.disconnect();}
    return;
  }
  if(!wifiWasUp) {
    wifiWasUp=true; Serial.print("WiFi IP ESP32: "); Serial.println(WiFi.localIP());
  }
  if(mqtt.connected()) {mqtt.loop(); return;}
  if(millis()-mqttRetryAt<3000) return;
  mqttRetryAt=millis();
  String id="nhom10-door-"+String((uint32_t)ESP.getEfuseMac(),HEX);
  if(mqtt.connect(id.c_str())) {
    mqtt.subscribe(TOPIC_PROTECT); mqtt.subscribe(TOPIC_BUZZER);
    lastThreshold=-1; publishDoor();
    publishText(TOPIC_PROTECT_STATUS,protection?"true":"false",true);
    Serial.println("Da ket noi MQTT va subscribe topic");
  } else Serial.printf("MQTT loi: %d\n",mqtt.state());
}
