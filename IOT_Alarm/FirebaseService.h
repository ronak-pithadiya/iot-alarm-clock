#pragma once

#include <Firebase_ESP_Client.h>
#include "AlarmManager.h"

class FirebaseService {
public:
  void begin();

  void updateTime(String timeStr);
  void setOnline(bool status);

  void fetchAlarms(Alarm* alarms, int &count);

  void handleRuntime(bool &alarmTriggered);

  void triggerToFirebase(String alarmId, String alarmLabel);
  void stopToFirebase(String alarmLabel);

  void logHistory(String label, String action);
  bool shouldStopAlarm();

private:
  FirebaseData fbdo;
  FirebaseAuth auth;
  FirebaseConfig config;

  unsigned long lastRead = 0;
  const unsigned long interval = 10000;

  bool triggerLogged = false;
  bool stopLogged = false;
};