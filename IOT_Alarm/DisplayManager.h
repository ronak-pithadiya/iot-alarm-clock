#pragma once
#include <LiquidCrystal_I2C.h>
#include <RtcDS3231.h>

class DisplayManager {
public:
  void begin();
  void update(RtcDateTime now, bool alarm, String label,
            int nextHour, int nextMin, String nextLabel, bool hasNext);

private:
  LiquidCrystal_I2C lcd = LiquidCrystal_I2C(0x27, 16, 2);
  int screenIndex = 0;
  unsigned long lastChange = 0;
};