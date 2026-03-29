#pragma once
#include <Wire.h>
#include <RtcDS3231.h>

class RTCManager {
public:
  void begin();
  void syncTime();
  RtcDateTime now();

private:
  RtcDS3231<TwoWire> rtc = RtcDS3231<TwoWire>(Wire);
};