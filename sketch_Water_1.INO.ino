#define BLYNK_TEMPLATE_ID "TMPL6jUorEAPX"
#define BLYNK_TEMPLATE_NAME "Water Level Monitoring"
#define BLYNK_AUTH_TOKEN "q-4hJaCk3YjPk4Qy1QLHqueSuQwpoFWv"

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

// Wi-Fi
char ssid[] = "PrinceBot_2.4G";
char pass[] = "aaaaaaaa";

// Ultrasonic HC-SR04 pins
const int trigPin = 34;
const int echoPin = 35;

// ความสูงแก้ว (Max Distance) cm
const float glassHeightCm = 12.0; // ปรับตามแก้วจริง

// Virtual Pin
#define VPIN_WATER_LEVEL V1

void setup() {
  Serial.begin(115200);

  // เชื่อมต่อ Blynk
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  // ตั้งค่า Pin
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
}

void loop() {
  Blynk.run();

  // วัดระยะน้ำ
  long duration;
  float distanceCm;
  
  // ส่งสัญญาณ Trig
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // อ่าน Echo
  duration = pulseIn(echoPin, HIGH);
  distanceCm = duration * 0.034 / 2; // แปลงเป็น cm

  // แปลงเป็น % น้ำ (Top-Down)
  float waterPercent = (glassHeightCm - distanceCm) / glassHeightCm * 100.0;
  if (waterPercent < 0) waterPercent = 0;
  if (waterPercent > 100) waterPercent = 100;

  // ส่งค่าไป Blynk
  Blynk.virtualWrite(VPIN_WATER_LEVEL, waterPercent);

  // แสดงค่า Serial Monitor
  Serial.print("Distance (cm): ");
  Serial.print(distanceCm);
  Serial.print(" | Water Level (%): ");
  Serial.println(waterPercent);

  delay(1000); // อ่านทุก 1 วินาที
}
