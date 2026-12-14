#include <WiFi.h>
#include <PubSubClient.h>
#include <ESP32Servo.h>

// ================== 1. THÔNG TIN MẠNG & MQTT ==================
const char* ssid        = "????";
const char* password    = "M@rseiles23";
const char* mqtt_server = "10.79.124.198"; // Đổi thành IPv4 máy tính chạy Mosquitto
const int   mqtt_port   = 1883;

const char* TOPIC_KHOANG_CACH = "nhom10/cua/khoang-cach";
const char* TOPIC_NGUONG      = "nhom10/cua/nguong";
const char* TOPIC_BAO_VE      = "nhom10/cua/bao-ve/lenh";
const char* TOPIC_COI         = "nhom10/cua/coi/lenh";
  
// ================== 2. KHAI BÁO CHÂN PHẦN CỨNG ==================
const int TRIG_PIN   = 26; // HC-SR04 Trig
const int ECHO_PIN   = 27; // HC-SR04 Echo
const int POT_PIN    = 34; // Biến trở chỉnh ngưỡng (nguồn 3V3)
const int LED_PIN    = 2;  // LED xanh báo chế độ bảo vệ
const int BUZZER_PIN = 4;  // Còi Buzzer

WiFiClient espClient;
PubSubClient client(espClient);

bool cheDoBaoVe = false;
unsigned long lastMqttPublish = 0;
unsigned long lastMqttRetry   = 0;
int lastThreshold = -1;

float docKhoangCachCM() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) return -1;

  float distance = duration * 0.0343 / 2.0;
  if (distance < 3.0 || distance > 400.0) return -1;
  return distance;
}

int docNguongBienTro() {
  long sum = 0;
  for (int i = 0; i < 10; i++) {
    sum += analogRead(POT_PIN);
    delay(2);
  }
  return map(sum / 10, 0, 4095, 10, 100);
}

void callback(char* topic, byte* payload, unsigned int length) {
  String message = "";
  for (unsigned int i = 0; i < length; i++) {
    message += (char)payload[i];
  }
  message.trim();

  if (String(topic) == TOPIC_BAO_VE) {
    if (message == "true" || message == "1" || message == "ON") {
      cheDoBaoVe = true;
      digitalWrite(LED_PIN, HIGH);
      Serial.println("[BAO VE] DA BAT");
    } else if (message == "false" || message == "0" || message == "OFF") {
      cheDoBaoVe = false;
      digitalWrite(LED_PIN, LOW);
      Serial.println("[BAO VE] DA TAT");
    }
  }

  if (String(topic) == TOPIC_COI && message == "TEST") {
    digitalWrite(BUZZER_PIN, HIGH);
    delay(300);
    digitalWrite(BUZZER_PIN, LOW);
  }
}

void kiemTraKetNoiMQTT() {
  if (WiFi.status() != WL_CONNECTED || client.connected()) return;

  unsigned long now = millis();
  if (now - lastMqttRetry >= 3000) {
    lastMqttRetry = now;
    Serial.print("Dang ket noi MQTT Broker...");
    String clientId = "ESP32_Nhom10_" + String(random(0xffff), HEX);
    if (client.connect(clientId.c_str())) {
      Serial.println("Thanh cong!");
      client.subscribe(TOPIC_BAO_VE);
      client.subscribe(TOPIC_COI);
      lastThreshold = -1;
    } else {
      Serial.println("That bai (rc=" + String(client.state()) + ")");
    }
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(POT_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  Serial.print("Dang ket noi WiFi");
  WiFi.begin(ssid, password);
  int thuKetNoi = 0;
  while (WiFi.status() != WL_CONNECTED && thuKetNoi < 20) {
    delay(500);
    Serial.print(".");
    thuKetNoi++;
  }
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi da ket noi! IP ESP32: " + WiFi.localIP().toString());
  } else {
    Serial.println("\nChua ket noi duoc WiFi!");
  }

  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);
}

void loop() {
  kiemTraKetNoiMQTT();
  if (client.connected()) {
    client.loop();
  }

  unsigned long now = millis();
  if (now - lastMqttPublish >= 500) {
    lastMqttPublish = now;

    int nguongHienTai = docNguongBienTro();
    float kc = docKhoangCachCM();

    // 1. Gửi ngưỡng biến trở khi có thay đổi >= 2 cm
    if (client.connected() && (lastThreshold == -1 || abs(nguongHienTai - lastThreshold) >= 2)) {
      lastThreshold = nguongHienTai;
      client.publish(TOPIC_NGUONG, String(nguongHienTai).c_str());
    }

    // 2. Gửi khoảng cách HC-SR04
    if (kc > 0) {
      String payload = String(kc, 1);
      if (client.connected()) {
        client.publish(TOPIC_KHOANG_CACH, payload.c_str());
      }
      Serial.printf("[OK] KC: %.1f cm | Nguong: %d cm | Bao ve: %s\n",
                    kc, nguongHienTai, cheDoBaoVe ? "BAT" : "TAT");
    } else {
      Serial.println("[LOI HC-SR04] Khong doc duoc khoang cach (kiem tra day 26, 27, VIN)");
    }
  }
}