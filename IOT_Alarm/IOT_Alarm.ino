#include "Config.h"
#include "WiFiManagerCustom.h"
#include "FirebaseService.h"
#include "RTCManager.h"
#include "AlarmManager.h"
#include "DisplayManager.h"
#include "BuzzerManager.h"

WiFiManagerCustom wifi;
FirebaseService firebase;
RTCManager rtc;
AlarmManager alarm;
DisplayManager display;
BuzzerManager buzzer;

Alarm alarmList[10];
int alarmCount = 0;
unsigned long lastTick = 0;
String lastActiveLabel = "";

void setup() {
  Serial.begin(115200);

  wifi.begin();
  firebase.begin();

  rtc.begin();
  rtc.syncTime();

  display.begin();
  buzzer.begin(BUZZER_PIN);
}

void loop() {

  wifi.loop();

  RtcDateTime now = rtc.now();

  static unsigned long lastFetch = 0;
  static unsigned long lastUI = 0;

  // 📥 Fetch alarms every 2 sec (FIXED)
  if (millis() - lastFetch >= 2000) {
    lastFetch = millis();

    firebase.fetchAlarms(alarmList, alarmCount);

    #if DEBUG
      Serial.println("📡 UPDATED ALARMS:");
      Serial.print("Count: ");
      Serial.println(alarmCount);

      // 🔥 DEBUG
      for (int i = 0; i < alarmCount; i++) {
        Serial.printf("Alarm %d → %02d:%02d | %s\n",
                      i,
                      alarmList[i].hour,
                      alarmList[i].minute,
                      alarmList[i].enabled ? "ON" : "OFF");
      }
    #endif
  }

  // 🔥 MULTI-ALARM CHECK
  bool triggered = false;
  String activeId = "";
  String activeLabel = "";

  #if DEBUG
    Serial.printf("⏰ NOW %02d:%02d:%02d\n", now.Hour(), now.Minute(), now.Second());
  #endif

  for (int i = 0; i < alarmCount; i++) {

    Alarm a = alarmList[i];

    #if DEBUG
      Serial.printf("➡ Checking %02d:%02d | enabled=%d\n", a.hour, a.minute, a.enabled);
    #endif

    if (!a.enabled) continue;
    if (a.repeat[now.DayOfWeek()] != 1) continue;

    if (now.Hour() == a.hour &&
        now.Minute() == a.minute &&
        now.Second() < 10) {

      triggered = true;
      activeId = a.id;
      activeLabel = a.label;
      lastActiveLabel = a.label;

      #if DEBUG
        Serial.println("🔥 ALARM TRIGGERED");
      #endif
      
      break;  // ✅ only one alarm at a time
    }
  }

  // 🔊 BUZZER CONTROL
  buzzer.update(triggered);

  // 🔥 FIREBASE SYNC (ONLY ON CHANGE)
  static bool lastState = false;

  if (triggered && !lastState) {
    firebase.triggerToFirebase(activeId, activeLabel);
  }

  if (!triggered && lastState) {
    firebase.stopToFirebase(lastActiveLabel);
    lastActiveLabel = "";
  }

  lastState = triggered;

  // 🖥 UI + TIME UPDATE every 1 sec
  if (millis() - lastUI >= 1000) {
    lastUI = millis();

    char timeStr[9];
    sprintf(timeStr, "%02d:%02d:%02d",
            now.Hour(), now.Minute(), now.Second());

    firebase.updateTime(timeStr);
    firebase.setOnline(wifi.isConnected());

    // 🔥 CORRECT NEXT ALARM LOGIC
    int currentMinutes = now.Hour() * 60 + now.Minute();
    int bestDiff = 1440;
    int bestIndex = -1;

    for (int i = 0; i < alarmCount; i++) {

      if (!alarmList[i].enabled) continue;
      if (alarmList[i].repeat[now.DayOfWeek()] != 1) continue;

      int alarmMinutes = alarmList[i].hour * 60 + alarmList[i].minute;

      // ❌ SKIP PAST ALARMS (IMPORTANT)
      if (alarmMinutes <= currentMinutes) continue;

      int diff = alarmMinutes - currentMinutes;

      // ✅ if passed → move to next day
      if (diff <= 0) diff += 1440;

      if (diff < bestDiff) {
        bestDiff = diff;
        bestIndex = i;
      }
    }

    int nh = 0, nm = 0;
    String nl = "";
    bool hasNext = false;

    if (bestIndex != -1) {
      nh = alarmList[bestIndex].hour;
      nm = alarmList[bestIndex].minute;
      nl = alarmList[bestIndex].label;
      hasNext = true;
    }

    // 🖥 DISPLAY UPDATE
    display.update(now, triggered, activeLabel, nh, nm, nl, hasNext);
  }
}