#include "BuzzerManager.h"

void BuzzerManager::begin(int pin) {
  _pin = pin;
  pinMode(_pin, OUTPUT);
  digitalWrite(_pin, LOW);
}

void BuzzerManager::update(bool active) {

  if (!active) {
    digitalWrite(_pin, LOW);
    state = false;           // ✅ reset state
    prev = millis();         // ✅ reset timer
    return;
  }

  // ✅ toggle every 500ms
  if (millis() - prev >= 500) {
    prev = millis();
    state = !state;
    digitalWrite(_pin, state ? HIGH : LOW);
  }
}