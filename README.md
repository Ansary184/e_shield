# 🛡️ E-Shield (الدرع الإلكتروني)
**An Advanced IoT-Based Epilepsy Monitoring & Alert System**

![Node.js](https://img.shields.io/badge/Node.js-43853D?style=for-the-badge&logo=node.js&logoColor=white)
![Express.js](https://img.shields.io/badge/Express.js-404D59?style=for-the-badge)
![Socket.io](https://img.shields.io/badge/Socket.io-010101?style=for-the-badge&logo=socket.io&logoColor=white)
![ESP32](https://img.shields.io/badge/ESP32-000000?style=for-the-badge&logo=espressif&logoColor=white)
![TailwindCSS](https://img.shields.io/badge/Tailwind_CSS-38B2AC?style=for-the-badge&logo=tailwind-css&logoColor=white)

## 📌 عن المشروع (About The Project)
**E-Shield** هو نظام ذكي متكامل لإنقاذ وحماية مرضى الصرع. يتكون المشروع من سوار إلكتروني يلبسه المريض، يتواصل مع لوحة تحكم سحابية (Web Dashboard) لمراقبة حالته الصحية لحظياً. 
يعتمد النظام على خوارزمية "تأكيد مزدوج" تدمج بين قراءات (نشاط العضلات EMG + الاهتزاز الزاوي Gyroscope) لاكتشاف نوبات الصرع بدقة متناهية، مع إرسال تنبيهات طوارئ فورية وموقع المريض لأهله.

---

## ✨ المميزات الرئيسية (Key Features)
- **مراقبة حيوية لحظية (Real-time Monitoring):** عرض نبض القلب (BPM) ونشاط العضلات (EMG) في رسوم بيانية حية.
- **تحديد الموقع بدقة (GPS Tracking):** تتبع موقع المريض على الخريطة لحظياً.
- **اكتشاف النوبات والسقوط (Seizure & Fall Detection):** خوارزمية ذكية تمنع الإنذارات الكاذبة.
- **نظام التنبيه المسبق (Pre-Alert System):** اهتزاز صامت للسوار لمدة 7 ثوانٍ قبل إطلاق الطوارئ، لإعطاء المريض فرصة الإلغاء.
- **إنذارات الطوارئ (Emergency Alerts):** إنذار صوتي محلي وإرسال SMS برابط خرائط جوجل.
- **سجل الأحداث (Event Logging):** تسجيل وتخزين بيانات النوبات في ملفات `JSON` لاستخدامها في التشخيص الطبي.
- **واجهة عصرية (Material You Dashboard):** تصميم متجاوب يدعم الوضع الليلي والنهاري (Dark/Light Mode).

---

## 🛠️ التقنيات المستخدمة (Tech Stack)
### 1. طبقة الهاردوير (Hardware)
- **Microcontroller:** ESP32 (Dual-core).
- **Sensors:** MPU6050 (Accelerometer/Gyro), MAX30102 (Heart Rate), Analog EMG Sensor.
- **Modules:** SIM800L (GSM for SMS), NEO-6M (GPS Module).

### 2. طبقة السيرفر (Backend)
- **Runtime:** Node.js
- **Framework:** Express.js
- **Real-time Engine:** Socket.io

### 3. طبقة واجهة المستخدم (Frontend)
- **Design:** HTML5, Tailwind CSS (Dark Mode supported).
- **Libraries:** Chart.js (Live Charts), Leaflet.js (Live Maps).

---

## 🚀 كيفية التشغيل (Getting Started)

### 1. تشغيل السيرفر (Backend Setup)
تأكد من تثبيت [Node.js](https://nodejs.org/) على جهازك، ثم قم بتنفيذ الأوامر التالية في الـ Terminal:

```bash
# استنساخ المستودع
git clone [https://github.com/ansary184/e_shield.git](https://github.com/ansary184/e_shield.git)

# الدخول لمجلد المشروع
cd e-shield

# تثبيت الحزم والمكتبات المطلوبة
npm install

# تشغيل السيرفر
node server.js