#define BLYNK_TEMPLATE_ID "TMPL6jUorEAPX"
#define BLYNK_TEMPLATE_NAME "Water Level Monitoring"
#define BLYNK_AUTH_TOKEN "q-4hJaCk3YjPk4Qy1QLHqueSuQwpoFWv"

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

// Wi-Fi
char ssid[] = "PrinceBot_2.4G";
char pass[] = "aaaaaaaa";

// Ultrasonic pins (ตามที่ต่อ) เราใช้ขา digitalค่ะ
const int trigPin = 34;
const int echoPin = 35;

// ข้อมูลความสูงแก้ว
const float glassHeight = 18.0;   // ความสูงแก้วจริง (cm) ใช้แก้ว 32 Oz ของ 7-11 ค่ะ
const float sensorOffset = 1.3;   // เซนเซอร์ยื่นลงในแก้ว (cm)ยื่นลงแก้ว 1.3 cm

long duration;
float distanceCM;

void setup() {
  Serial.begin(115200);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

// ฟังก์ชันอ่าน Ultrasonic แบบเฉลี่ยค่า 5 ครั้ง (ลดการแกว่ง)
float readUltrasonic() {
  float total = 0;

  for (int i = 0; i < 5; i++) {
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);

    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    duration = pulseIn(echoPin, HIGH, 30000); // timeout 30ms
    float dist = duration * 0.034 / 2;
    total += dist;

    delay(10);
  }

  return total / 5.0;  // ค่าเฉลี่ย
}

void loop() {
  Blynk.run();

  float rawDistance = readUltrasonic();   // ระยะจากเซนเซอร์ถึงผิวน้ำ
  float waterDepth = glassHeight - (rawDistance - sensorOffset);

  if (waterDepth < 0) waterDepth = 0;
  if (waterDepth > glassHeight) waterDepth = glassHeight;

  int percent = (waterDepth / glassHeight) * 100.0;

  Serial.print("Distance: ");
  Serial.print(rawDistance);
  Serial.print(" cm | Level: ");
  Serial.print(percent);
  Serial.println("%");

  // ส่งค่าไป Blynk (V1)
  Blynk.virtualWrite(V1, percent);

  delay(200);  // อัปเดตเร็วขึ้น (200 ms)
}
