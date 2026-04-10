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

## 🔌 تصميم الدائرة الكهربائية (Circuit & Wiring)
تم تصميم الدائرة الإلكترونية وتوزيع الطاقة بدقة لضمان استقرار النظام وعدم تداخل الإشارات بين الحساسات وموديولات الاتصال.
- 🖼️ **مخطط التوصيل:** يمكنك الاطلاع على صورة التوصيلات التفصيلية داخل مجلد `hardware/`.
- 🔗 **التصميم التفاعلي:** [اضغط هنا لمشاهدة تصميم الدائرة والمحاكاة التفاعلية](https://app.cirkitdesigner.com/project/054182e8-9faa-4946-af6b-b3da747a2eaf)

---

## 📂 هيكل المشروع (Project Structure)
المستودع مقسم إلى ثلاثة أجزاء رئيسية (Monorepo) لضمان التنظيم والاحترافية:
```text
e-shield/
│
├── firmware/                 # كود الميكروكنترولر
│   └── e-shield_esp32.ino    # كود الـ ESP32 (Arduino C++)
│
├── server/                   # ملفات السيرفر ولوحة التحكم
│   ├── public/               # ملفات واجهة المستخدم (Frontend)
│   ├── server.js             # الكود الرئيسي للسيرفر (Node.js)
│   └── package.json          # الاعتماديات
│
├── hardware/                 # مخططات الدوائر والهاردوير
│   └── wiring_diagram.png    # صورة مخطط التوصيل (Wiring Diagram)
│
└── README.md                 # ملف الوصف (هذا الملف)

---

🚀 كيفية التشغيل (Getting Started)
1. تشغيل السيرفر (Backend Setup)
تأكد من تثبيت Node.js على جهازك، ثم نفذ الأوامر التالية:

# استنساخ المستودع
git clone [https://github.com/your-username/e-shield.git](https://github.com/your-username/e-shield.git)

# الدخول لمجلد السيرفر
cd e-shield/server

# تثبيت الحزم المطلوبة (سيتم تجاهل رفع node_modules بفضل .gitignore)
npm install

# تشغيل السيرفر
node server.js

السيرفر سيعمل افتراضياً على البورت http://localhost:3000.

---

2. تهيئة السوار (ESP32 Setup)
اذهب إلى مجلد firmware/ وافتح ملف e-shield_esp32.ino باستخدام Arduino IDE.

قم بتعديل إعدادات الشبكة والسيرفر في بداية الكود:

const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";
const char* serverUrl = "http://YOUR_LOCAL_IP:3000/update-sensor"; 
const char* emergencyPhone = "+201xxxxxxxxx"; // رقم الطوارئ


تأكد من تثبيت مكتبة SparkFun MAX3010x و TinyGPS++ و ArduinoJson من مدير المكتبات.

قم برفع الكود (Upload) إلى بوردة الـ ESP32.

---

🤝 فريق العمل (Team & Credits)
تم تصميم وتطوير هذا النظام الشامل (Hardware & Software) بواسطة:

م. أنصاري محمود (Eng. Ansary Mahmoud) - Full-Stack Development & Systems Integration


أعضاء الفريق: [
    معاذ محمد نصر
    كريم هاني كرم
    فتحي عبدالرحمن
]

صُنع بشغف لإنقاذ الأرواح 💙