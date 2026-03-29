#pragma once
#include <Arduino.h>

class BuzzerManager {
public:
  void begin(int pin);
  void update(bool active);

private:
  int _pin;
  bool state = false;
  unsigned long prev = 0;
};