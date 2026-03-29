#pragma once
#include <Arduino.h>
#include <RtcDS3231.h>

struct Alarm {
  String id;
  int hour;
  int minute;
  String label;
  bool enabled;
  int repeat[7];
};

class AlarmManager {
public:
  void setAlarms(Alarm* list, int count);
  void update(RtcDateTime now);

  bool isTriggered();
  void stop();
  String getActiveId();
  String getActiveLabel();
  bool getNextAlarm(RtcDateTime now, int &hour, int &minute, String &label);

private:
  Alarm alarms[10];
  int alarmCount = 0;

  String activeId; 
  bool triggered = false;
  String activeLabel = "";
  int lastMinute = -1;
};