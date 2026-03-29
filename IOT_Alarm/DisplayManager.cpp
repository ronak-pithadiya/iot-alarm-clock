#include "DisplayManager.h"

void DisplayManager::begin() {
  lcd.init();
  lcd.backlight();
}

void DisplayManager::update(RtcDateTime now, bool alarm, String label,
                            int nextHour, int nextMin, String nextLabel, bool hasNext) {

  if (alarm) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("ALARM !!!");
    lcd.setCursor(0, 1);
    lcd.print(label);
    return;
  }

  // screen switching
  if (millis() - lastChange > 3000) {
    screenIndex++;
    if (screenIndex > 2) screenIndex = 0;
    lcd.clear();
    lastChange = millis();
  }

  switch (screenIndex) {

    // ⏰ Current Time
    case 0:
      lcd.setCursor(0, 0);
      lcd.printf("Time %02d:%02d:%02d",
                 now.Hour(), now.Minute(), now.Second());

      lcd.setCursor(0, 1);
      lcd.print("IoT Alarm");
      break;

    // ⏭ Next Alarm
    case 1:
      lcd.setCursor(0, 0);
      lcd.print("Next Alarm");

      lcd.setCursor(0, 1);

      if (hasNext) {
        lcd.printf("%02d:%02d %s",
                   nextHour,
                   nextMin,
                   nextLabel.c_str());
      } else {
        lcd.print("No Alarm");
      }
      break;

    // 📡 Status
    case 2:
      lcd.setCursor(0, 0);
      lcd.print("Device Status");

      lcd.setCursor(0, 1);
      lcd.print("Running...");
      break;
  }
}