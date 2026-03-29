#include "RTCManager.h"
#include <time.h>

const char* ntpServer = "pool.ntp.org";
const long gmtOffset_sec = 19800;

void RTCManager::begin() {
  Wire.begin(D2, D1);
  rtc.Begin();
}

void RTCManager::syncTime() {
  configTime(gmtOffset_sec, 0, ntpServer);

  struct tm timeinfo;
  int retry = 0;

  while (!getLocalTime(&timeinfo) && retry < 10) {
    delay(2000);
    retry++;
  }

  if (retry >= 10) return;

  rtc.SetDateTime(RtcDateTime(
    timeinfo.tm_year + 1900,
    timeinfo.tm_mon + 1,
    timeinfo.tm_mday,
    timeinfo.tm_hour,
    timeinfo.tm_min,
    timeinfo.tm_sec
  ));
}

RtcDateTime RTCManager::now() {
  return rtc.GetDateTime();
}