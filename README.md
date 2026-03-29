# ⏰ IoT Alarm Clock (ESP8266 + Firebase + Web Dashboard)

![ESP8266](https://img.shields.io/badge/ESP8266-IoT-blue?style=for-the-badge)
![Firebase](https://img.shields.io/badge/Firebase-Realtime-orange?style=for-the-badge)
![Arduino](https://img.shields.io/badge/Arduino-IDE-teal?style=for-the-badge)
![Web UI](https://img.shields.io/badge/Web-Dashboard-purple?style=for-the-badge)
![Status](https://img.shields.io/badge/Status-Working-success?style=for-the-badge)
![Stars](https://img.shields.io/github/stars/ronak-pithadiya/iot-alarm-clock?style=social)

A **Smart IoT Alarm System** built using ESP8266 that syncs with Firebase in real-time and can be fully controlled via a modern web dashboard.

> 🚀 Control alarms remotely, track history, snooze/stop alarms, and monitor device status — all in real-time.

---

## 🧠 Overview

This project combines:

* 📡 ESP8266 (NodeMCU)
* ☁️ Firebase Realtime Database
* 🌐 Web Dashboard (HTML + JS)

It allows you to:

* Set multiple alarms
* Sync with cloud instantly
* Control alarms remotely
* View alarm history

---

## 🚀 Features

### 🔔 Device Features

* ⏰ Multiple alarms support
* 🔁 Repeat days (Sun–Sat)
* 🔊 Buzzer alert system
* 🕒 RTC (DS3231) based accurate time
* 📶 WiFi Manager (custom captive portal)
* 🖥 LCD Display:

  * Current time
  * Next alarm
  * Device status

---

### ☁️ Firebase Features

* 🔄 Real-time data sync
* 📲 Remote alarm control (Stop / Snooze)
* 🧾 Alarm history logging
* 📡 Device online/offline tracking

---

### 🌐 Web Dashboard Features

* ➕ Add new alarm (time + label)
* 📅 Select repeat days
* 📋 View all alarms
* ✅ Enable / disable alarms
* ⏰ Live device time display
* 🔔 Current alarm status
* 💤 Snooze (5 / 10 minutes)
* ⛔ Stop alarm remotely
* 🧾 Alarm history viewer
* 🌙 Dark / Light theme toggle
* ⚡ Real-time updates via Firebase

---

## 📁 Project Structure

```
iot-alarm-clock/
│
├── IOT_Alarm (firmware)/   # ESP8266 Arduino Code
│   ├── Iot_Alarm.ino
│   ├── AlarmManager.cpp
│   ├── DisplayManager.cpp
│   ├── FirebaseService.cpp
│   ├── RTCManager.cpp
│   ├── BuzzerManager.cpp
│   └── ...
│
├── web-dashboard/          # Web UI (Firebase-based)
│   ├── index.html
│   ├── styles.css
│   ├── app.js
│   ├── ui.js
│   └── firebase.js
│
└── README.md
```

---

## 🔥 Firebase Database Structure

### 🔹 `/alarms`

Stores all alarms.

```json
{
  "alarmId": {
    "hour": 19,
    "minute": 55,
    "label": "Alarm",
    "enabled": true,
    "repeat": [1,1,1,1,1,1,1]
  }
}
```

### 🧠 Notes:

* `repeat[0] = Sunday`
* `repeat[6] = Saturday`
* `1 = active`, `0 = inactive`

---

### 🔹 `/device`

Device status and time.

```json
{
  "time": "19:56:53",
  "online": true
}
```

---

### 🔹 `/runtime`

Controls current alarm state.

```json
{
  "triggered": false,
  "active_alarm": "alarmId",
  "snooze_until": "17:41"
}
```

---

### 🔹 `/history`

Logs all alarm events.

```json
{
  "id": {
    "time": "19:18",
    "alarm": "Alarm",
    "action": "triggered"
  }
}
```

### 🧾 Actions:

* `"triggered"`
* `"stopped"`

---

## ⚙️ Hardware Requirements

* ESP8266 (NodeMCU)
* DS3231 RTC Module
* 16x2 I2C LCD Display
* Buzzer
* Jumper wires

---

## 🔌 Basic Wiring

| Component | ESP8266 Pin |
| --------- | ----------- |
| RTC SDA   | D2          |
| RTC SCL   | D1          |
| LCD SDA   | D2          |
| LCD SCL   | D1          |
| Buzzer    | D8          |

---

## 🛠 Setup Guide

### 1️⃣ Upload Firmware

* Open project in Arduino IDE
* Install required libraries:

  * Firebase ESP Client
  * RTClib / RtcDS3231
  * LiquidCrystal I2C
* Upload to ESP8266

---

### 2️⃣ Connect WiFi

* Device creates hotspot: `AlarmClock_Setup`
* Open browser → configure WiFi

---

### 3️⃣ Setup Firebase

* Create Firebase Realtime DB
* Add structure (see above)
* Add credentials in `Config.h`

---

### 4️⃣ Run Device

* Device syncs time via NTP
* Fetches alarms from Firebase
* Displays data on LCD

---

### 5️⃣ Use Web Dashboard

* Open dashboard (local or hosted)
* Manage alarms in real-time

---

## 🌐 Web Dashboard

The dashboard communicates directly with Firebase:

* No backend required
* Real-time updates
* Fully responsive UI

---

## 🔥 Alarm Logic Explained

* Alarm triggers when:

  ```
  hour == alarm.hour
  minute == alarm.minute
  second < 10
  ```

* Uses **repeat array** to filter days

* Prevents duplicate triggers using time window

---

## 🧪 Example Scenario

### Situation:

* Current time → `17:18`
* Alarms:

  * `17:19`
  * `17:20`

### Behavior:

1. At **17:19** → Alarm rings ✅
2. After stop → Next alarm becomes **17:20**
3. After **17:20** → No more alarms shown

---

## 🐞 Debug Mode

Enable logs:

```cpp
#define DEBUG 1
```

Disable logs:

```cpp
#define DEBUG 0
```

---

## 👨‍💻 Author

**Ronak Pithadiya**

---

## 💡 Future Improvements

* 📱 Mobile app integration
* 🔊 Custom alarm tones
* 🌍 Timezone auto-detection
* 📊 Analytics dashboard

---

## ⭐ Final Note

This is a **complete IoT system** combining:

* Embedded firmware
* Cloud backend
* Web interface

Built for learning, projects, and real-world use 🚀

---
