#pragma once
#include <Arduino.h>
#include <LiquidCrystal.h>

struct LcdUi {
  LiquidCrystal lcd;
  bool enabled;

  LcdUi(uint8_t rs, uint8_t en, uint8_t d4, uint8_t d5, uint8_t d6, uint8_t d7)
    : lcd(rs, en, d4, d5, d6, d7), enabled(true) {}

  void begin() {
    if (!enabled) return;
    lcd.begin(16, 2);
    clear();
  }

  void clear() {
    if (!enabled) return;
    lcd.clear();
  }

  void show_line1(const __FlashStringHelper* msg) {
    if (!enabled) return;
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(msg);
  }

  void show_two_lines(const __FlashStringHelper* l1, const __FlashStringHelper* l2) {
    if (!enabled) return;
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(l1);
    lcd.setCursor(0, 1);
    lcd.print(l2);
  }
};
