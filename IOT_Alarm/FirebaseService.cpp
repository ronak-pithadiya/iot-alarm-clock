#include "FirebaseService.h"
#include "Config.h"
#include <time.h>

void FirebaseService::begin() {
  config.api_key = API_KEY;
  config.database_url = DATABASE_URL;
  config.signer.tokens.legacy_token = DATABASE_SECRET;

  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);
}

// 📤 Send time to Firebase
void FirebaseService::updateTime(String timeStr) {
  if (!Firebase.RTDB.setString(&fbdo, "/device/time", timeStr)) {
    #if DEBUG
      Serial.println("❌ Failed to update time");
    #endif
  }
}

// 📡 Online status
void FirebaseService::setOnline(bool status) {
  Firebase.RTDB.setBool(&fbdo, "/device/online", status);
}

// 📥 Fetch alarms
void FirebaseService::fetchAlarms(Alarm* alarms, int &count) {

  // ❌ Skip if interval hasn't passed
  if (millis() - lastRead < interval) return;

  // ❌ Firebase read failed → keep old alarms
  if (!Firebase.RTDB.getJSON(&fbdo, "/alarms")) {
    #if DEBUG
      Serial.println("❌ Firebase read failed");
    #endif
    return;
  }

  FirebaseJson json = fbdo.jsonObject();
  size_t len = json.iteratorBegin();

  if (len == 0) {
    #if DEBUG
      Serial.println("⚠ No alarms in Firebase");
    #endif
    json.iteratorEnd();
    return;
  }

  Alarm temp[10];
  int tempCount = 0;

  for (size_t i = 0; i < len; i++) {

    if (tempCount >= 10) break;

    int type;
    String key, value;
    json.iteratorGet(i, type, key, value);

    // ✅ ONLY process JSON objects (actual alarms)
    if (type != FirebaseJson::JSON_OBJECT) {
      continue;
    }

    FirebaseJson alarmJson;
    alarmJson.setJsonData(value);
    FirebaseJsonData data;

    temp[tempCount].id = key;

    // hour
    alarmJson.get(data, "hour");
    temp[tempCount].hour = data.intValue;

    // minute
    alarmJson.get(data, "minute");
    temp[tempCount].minute = data.intValue;

    // label
    alarmJson.get(data, "label");
    temp[tempCount].label = data.stringValue;

    // enabled
    alarmJson.get(data, "enabled");
    temp[tempCount].enabled = data.boolValue;

    // repeat
    FirebaseJsonData repeatData;
    alarmJson.get(repeatData, "repeat");

    if (repeatData.success) {
      FirebaseJsonArray arr;
      arr.setJsonArrayData(repeatData.stringValue);
      for (int j = 0; j < 7; j++) {
        FirebaseJsonData d;
        arr.get(d, j);
        temp[tempCount].repeat[j] = d.intValue;
      }
    } else {
      // fallback: allow all days
      for (int j = 0; j < 7; j++) temp[tempCount].repeat[j] = 1;
    }

    #if DEBUG
      Serial.printf("✅ Loaded Alarm %s %02d:%02d\n",
                  key.c_str(),
                  temp[tempCount].hour,
                  temp[tempCount].minute);
    #endif

    tempCount++;
  }

  json.iteratorEnd();

  // ✅ Only update if new valid alarms exist AND count changed
  if (tempCount > 0 && tempCount != count) {
    count = tempCount;
    for (int i = 0; i < tempCount; i++) {
      alarms[i] = temp[i];
    }

    #if DEBUG
      Serial.println("✅ Alarm list updated");
      Serial.println("Alarm Count: " + String(count));
    #endif
  } else if (tempCount == 0) {
    #if DEBUG
      Serial.println("⚠ No valid alarms parsed");
    #endif
  }

  lastRead = millis();
}

// 🔁 Runtime control (stop + snooze)
void FirebaseService::handleRuntime(bool &alarmTriggered) {

  // STOP from app
  if (Firebase.RTDB.getBool(&fbdo, "/runtime/triggered")) {
    if (!fbdo.boolData()) {
      alarmTriggered = false;
    }
  }

  // SNOOZE
  if (Firebase.RTDB.getString(&fbdo, "/runtime/snooze_until")) {

    String snooze = fbdo.stringData();

    if (snooze != "") {

      time_t now = time(nullptr);
      struct tm *t = localtime(&now);

      char current[6];
      sprintf(current, "%02d:%02d", t->tm_hour, t->tm_min);

      if (snooze == current) {
        Firebase.RTDB.setString(&fbdo, "/runtime/snooze_until", "");
        alarmTriggered = true;
      }
    }
  }
}

// 🚨 Trigger to Firebase
void FirebaseService::triggerToFirebase(String alarmId, String alarmLabel) {
  Firebase.RTDB.setBool(&fbdo, "/runtime/triggered", true);
  Firebase.RTDB.setString(&fbdo, "/runtime/active_alarm", alarmId);

  if (!triggerLogged) {
    logHistory(alarmLabel, "triggered");
    triggerLogged = true;
    stopLogged = false;
  }
}

// 🛑 Stop
void FirebaseService::stopToFirebase(String alarmLabel) {
  Firebase.RTDB.setBool(&fbdo, "/runtime/triggered", false);

  if (!stopLogged) {
    logHistory(alarmLabel, "stopped");
    stopLogged = true;
    triggerLogged = false;
  }
}

// 🧾 History log
void FirebaseService::logHistory(String label, String action) {

  String path = "/history/" + String(millis());

  FirebaseJson json;

  time_t now = time(nullptr);
  struct tm *t = localtime(&now);

  char timeStr[6];
  sprintf(timeStr, "%02d:%02d", t->tm_hour, t->tm_min);

  json.set("time", timeStr);
  json.set("alarm", label);
  json.set("action", action);

  Firebase.RTDB.setJSON(&fbdo, path, &json);
}

bool FirebaseService::shouldStopAlarm() {

  // 🔥 ONLY check if alarm is already triggered
  if (!Firebase.RTDB.getBool(&fbdo, "/runtime/triggered")) {
    return false;
  }

  return fbdo.boolData() == false;
}