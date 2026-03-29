#include "AlarmManager.h"

void AlarmManager::setAlarms(Alarm* list, int count) {

  bool changed = false;

  if (count != alarmCount) {
    changed = true;
  } else {
    for (int i = 0; i < count; i++) {
      if (alarms[i].hour != list[i].hour ||
          alarms[i].minute != list[i].minute) {
        changed = true;
        break;
      }
    }
  }

  if (!changed) return;

  alarmCount = count;

  for (int i = 0; i < count; i++) {
    alarms[i] = list[i];
  }
  
  #if DEBUG
    Serial.println("✅ Alarms updated in manager");
  #endif
}

void AlarmManager::update(RtcDateTime now) {

  int today = now.DayOfWeek();

  #if DEBUG
    Serial.printf("⏰ NOW %02d:%02d:%02d\n",
                now.Hour(), now.Minute(), now.Second());
  #endif

  for (int i = 0; i < alarmCount; i++) {
    
    #if DEBUG
      Serial.printf("➡ Checking %02d:%02d | enabled=%d | repeat=%d\n",
                  alarms[i].hour,
                  alarms[i].minute,
                  alarms[i].enabled,
                  alarms[i].repeat[today]);
    #endif

    if (!alarms[i].enabled) continue;
    if (alarms[i].repeat[today] == 0) continue;

    // ✅ FINAL TRIGGER LOGIC (BEST)
    if (now.Hour() == alarms[i].hour &&
        now.Minute() == alarms[i].minute &&
        now.Second() < 5) {

      if (!triggered) {

        #if DEBUG
          Serial.println("🔥 MATCH FOUND");
        #endif
        
        triggered = true;
        activeLabel = alarms[i].label;
        activeId = alarms[i].id;
      }
    }
  }
}

bool AlarmManager::getNextAlarm(RtcDateTime now, int &hour, int &minute, String &label) {

  if (alarmCount == 0) return false;

  int currentMinutes = now.Hour() * 60 + now.Minute();

  int bestDiff = 1440;
  int bestIndex = -1;

  int today = now.DayOfWeek();

  for (int i = 0; i < alarmCount; i++) {

    if (!alarms[i].enabled) continue;
    if (alarms[i].repeat[today] == 0) continue;

    int alarmMinutes = alarms[i].hour * 60 + alarms[i].minute;
    int diff = alarmMinutes - currentMinutes;

    if (diff < 0) diff += 1440;

    if (diff < bestDiff) {
      bestDiff = diff;
      bestIndex = i;
    }
  }

  if (bestIndex == -1) return false;

  hour = alarms[bestIndex].hour;
  minute = alarms[bestIndex].minute;
  label = alarms[bestIndex].label;

  return true;
}

bool AlarmManager::isTriggered() {
  return triggered;
}

void AlarmManager::stop() {
  triggered = false;
}

String AlarmManager::getActiveId() {
  return activeId;
}

String AlarmManager::getActiveLabel() {
  return activeLabel;
}