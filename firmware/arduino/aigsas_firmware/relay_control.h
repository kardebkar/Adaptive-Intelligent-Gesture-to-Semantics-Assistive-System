#pragma once
#include <Arduino.h>

// Active-low relay helper
struct RelayChannel {
  uint8_t pin;
  bool active_low;
  bool state_on;

  RelayChannel(uint8_t p = 255, bool activeLow = true)
    : pin(p), active_low(activeLow), state_on(false) {}

  void begin() {
    pinMode(pin, OUTPUT);
    off(); // default safe state
  }

  void on() {
    state_on = true;
    digitalWrite(pin, active_low ? LOW : HIGH);
  }

  void off() {
    state_on = false;
    digitalWrite(pin, active_low ? HIGH : LOW);
  }

  void toggle() {
    if (state_on) off();
    else on();
  }
};
