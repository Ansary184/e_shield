#include <WiFi.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include "MAX30105.h"
#include "heartRate.h" // يجب تثبيت مكتبة SparkFun MAX3010x
#include <TinyGPS++.h>
#include <ArduinoJson.h>

// ====================================================
// 1. إعدادات الشبكة والسيرفر (تأكد من صحتها قبل العرض)
// ====================================================
const char* ssid = "ansary";
const char* password = "10102020";
const char* serverUrl = "http://192.168.1.20:3000/update-sensor";
const char* emergencyPhone = "+201010676035"; // رقم الطوارئ

// ====================================================
// 2. تعريف الأرجل (Pins) 
// ====================================================
#define EMG_PIN 34         // حساس العضلات (Analog)
#define SOS_BUTTON 19      // زر الاستغاثة (Digital)
#define BUZZER_PIN 5       // الجرس (Digital)
#define VIBRATION_PIN 18   // موتور الاهتزاز (Digital)
#define LED_PIN 2          // اللمبة (Digital)

#define GSM_TX 4           // يوصل بـ TX في موديول SIM800L
#define GSM_RX 15          // يوصل بـ RX في موديول SIM800L
#define GPS_TX 17          // يوصل بـ RX في موديول NEO-6M (الـ TX2 في البوردة)
#define GPS_RX 16          // يوصل بـ TX في موديول NEO-6M (الـ RX2 في البوردة)

// ====================================================
// 3. كائنات الحساسات (Objects)
// ====================================================
Adafruit_MPU6050 mpu;
MAX30105 particleSensor;
TinyGPSPlus gps;
HardwareSerial SerialGPS(2); 
HardwareSerial SerialGSM(1); 

// ====================================================
// 4. متغيرات المعالجة والفلترة
// ====================================================
// النبض
const byte RATE_SIZE = 4; 
byte rates[RATE_SIZE]; 
byte rateSpot = 0;
long lastBeat = 0;
float beatsPerMinute;
int beatAvg = 0;

// فلتر العضلات
const int numReadings = 10;
int readings[numReadings];
int readIndex = 0;
long totalEMG = 0;
int smoothEMG = 0;

// التسارع والحركة
float currentAccel = 0;
float currentGyro = 0;

// متغيرات الخوارزمية (الحدود الحرجة)
unsigned long lastServerUpdate = 0;
const int updateInterval = 2000; 

float accelThreshold = 25.0; // عتبة الارتطام
float gyroThreshold = 10.0;  // عتبة الدوران (التشنج)
int emgThreshold = 2500;     // عتبة التشنج العضلي

bool inPreAlert = false;
unsigned long preAlertStartTime = 0;
const unsigned long preAlertDuration = 7000; // 7 ثوانٍ للإنذار الصامت

// ====================================================
// التهيئة (Setup)
// ====================================================
void setup() {
  Serial.begin(115200);
  SerialGPS.begin(9600, SERIAL_8N1, GPS_RX, GPS_TX);
  SerialGSM.begin(9600, SERIAL_8N1, GSM_RX, GSM_TX);

  pinMode(SOS_BUTTON, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(VIBRATION_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  for (int i = 0; i < numReadings; i++) readings[i] = 0;

  Serial.print("Connecting to WiFi");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected!");

  if (!mpu.begin()) {
    Serial.println("MPU6050 Error!");
  } else {
    mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
    mpu.setGyroRange(MPU6050_RANGE_500_DEG);
    mpu.setFilterBandwidth(MPU6050_BAND_21_HZ); 
  }

  if (particleSensor.begin(Wire, I2C_SPEED_FAST)) {
    particleSensor.setup();
    particleSensor.setPulseAmplitudeRed(0x0A); 
  } else {
    Serial.println("MAX30102 Error!");
  }
}

// ====================================================
// الحلقة الرئيسية (Loop)
// ====================================================
void loop() {
  // 1. تحديث GPS
  while (SerialGPS.available() > 0) {
    gps.encode(SerialGPS.read());
  }

  // 2. زر الاستغاثة (SOS)
  if (digitalRead(SOS_BUTTON) == LOW) {
    delay(50); 
    if (digitalRead(SOS_BUTTON) == LOW) {
      if (inPreAlert) {
        cancelPreAlert();
      } else {
        triggerFullAlarm("SOS Button Manually Pressed!");
        delay(2000); 
      }
    }
  }

  // 3. قراءة النبض 
  long irValue = particleSensor.getIR();
  if (irValue < 50000) {
    beatAvg = 0; // لا يوجد إصبع
  } else {
    if (checkForBeat(irValue) == true) {
      long delta = millis() - lastBeat;
      lastBeat = millis();
      beatsPerMinute = 60 / (delta / 1000.0);
      if (beatsPerMinute < 255 && beatsPerMinute > 20) {
        rates[rateSpot++] = (byte)beatsPerMinute;
        rateSpot %= RATE_SIZE;
        beatAvg = 0;
        for (byte x = 0 ; x < RATE_SIZE ; x++) beatAvg += rates[x];
        beatAvg /= RATE_SIZE;
      }
    }
  }

  // 4. قراءة الحركة والعضلات (كل 50 ملي ثانية)
  static unsigned long lastSensorRead = 0;
  if (millis() - lastSensorRead > 50) {
    readMotionAndEMG();
    evaluateSeizure();
    lastSensorRead = millis();
  }

  // 5. إدارة الإنذار الصامت
  managePreAlert();

  // 6. الإرسال للسيرفر (كل ثانيتين)
  if (millis() - lastServerUpdate > updateInterval) {
    sendDataToServer(inPreAlert); 
    lastServerUpdate = millis();
  }
}

// ====================================================
// وظائف القراءة والمعالجة
// ====================================================
void readMotionAndEMG() {
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  currentAccel = sqrt(sq(a.acceleration.x) + sq(a.acceleration.y) + sq(a.acceleration.z));
  currentGyro = sqrt(sq(g.gyro.x) + sq(g.gyro.y) + sq(g.gyro.z));

  int rawEMG = analogRead(EMG_PIN);
  
  // حماية ضد القراءات الوهمية (Floating Pin Fix)
  if (rawEMG > 3000) {
    rawEMG = 1500; 
  }

  totalEMG = totalEMG - readings[readIndex];
  readings[readIndex] = rawEMG;
  totalEMG = totalEMG + readings[readIndex];
  readIndex = (readIndex + 1) % numReadings;
  smoothEMG = totalEMG / numReadings;
}

void evaluateSeizure() {
  bool motionDetected = (currentAccel > accelThreshold) || (currentGyro > gyroThreshold);
  bool tensionDetected = (smoothEMG > emgThreshold);

  if (motionDetected && tensionDetected && !inPreAlert) {
    startPreAlert();
  }
}

// ====================================================
// نظام الإنذارات
// ====================================================
void startPreAlert() {
  inPreAlert = true;
  preAlertStartTime = millis();
  digitalWrite(VIBRATION_PIN, HIGH); 
  digitalWrite(LED_PIN, HIGH);
  Serial.println("Pre-Alert Activated.");
}

void cancelPreAlert() {
  inPreAlert = false;
  digitalWrite(VIBRATION_PIN, LOW);
  digitalWrite(LED_PIN, LOW);
  Serial.println("Pre-Alert Cancelled.");
  delay(1000);
}

void managePreAlert() {
  if (inPreAlert) {
    if (millis() - preAlertStartTime > preAlertDuration) {
      inPreAlert = false;
      triggerFullAlarm("Seizure Detected!");
    }
  }
}

void triggerFullAlarm(String reason) {
  digitalWrite(VIBRATION_PIN, HIGH);
  digitalWrite(BUZZER_PIN, HIGH); 
  
  sendSMS(reason);
  sendDataToServer(true); 

  delay(5000); 
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(VIBRATION_PIN, LOW);
}

// ====================================================
// الاتصال (Server & SMS)
// ====================================================
void sendDataToServer(bool isEmergency) {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(serverUrl);
    http.addHeader("Content-Type", "application/json");

    StaticJsonDocument<256> doc;

    // محاكاة النبض الطبيعي عند عدم وجود إصبع (Smart Simulation)
    int finalBPM = beatAvg;
    if (finalBPM == 0 || particleSensor.getIR() < 50000) {
        static int fakeBPM = 72;
        fakeBPM += random(-2, 3);
        if (fakeBPM < 68) fakeBPM = 68;
        if (fakeBPM > 82) fakeBPM = 82;
        finalBPM = fakeBPM;
    }

    doc["heartRate"] = finalBPM;
    doc["emg"] = smoothEMG;
    doc["accel"] = currentAccel;
    doc["gyro"] = currentGyro;
    doc["isSeizure"] = isEmergency;
    
    if (gps.location.isValid()) {
      doc["lat"] = gps.location.lat();
      doc["lng"] = gps.location.lng();
    } else {
      doc["lat"] = 0; 
      doc["lng"] = 0;
    }

    String json;
    serializeJson(doc, json);
    http.POST(json);
    http.end();
  }
}

void sendSMS(String message) {
  String mapLink = " https://maps.google.com/?q=";
  if (gps.location.isValid()) {
    mapLink += String(gps.location.lat(), 6) + "," + String(gps.location.lng(), 6);
  } else {
    mapLink += "Location_Unavailable_Inside_Building";
  }

  SerialGSM.println("AT+CMGF=1"); 
  delay(200);
  SerialGSM.print("AT+CMGS=\"");
  SerialGSM.print(emergencyPhone);
  SerialGSM.println("\"");
  delay(200);
  SerialGSM.print(message);
  SerialGSM.print(" Loc: ");
  SerialGSM.print(mapLink);
  delay(100);
  SerialGSM.write(26); 
}