#pragma once
#include <Arduino.h>

enum ActionType : uint8_t {
  ACTION_NONE = 0,
  ACTION_TEXT,
  ACTION_TOGGLE_BULB,
  ACTION_TOGGLE_FAN,
  ACTION_EMERGENCY
};

struct GestureAction {
  ActionType type;
  const __FlashStringHelper* text; // for LCD / serial logging
};

// Mapping reproduces the 3-sensor / 8-combination demo set:
// 000: I'm Well
// 001: Need Help
// 010: Bulb toggle
// 011: I'm Hungry
// 100: Fan toggle
// 101: Happy
// 110: I'm Unwell
// 111: Emergency + SMS
inline GestureAction gesture_from_bits(uint8_t bits) {
  switch (bits & 0x07) {
    case 0b000: return {ACTION_TEXT,        F("I'm Well")};
    case 0b001: return {ACTION_TEXT,        F("Need Help")};
    case 0b010: return {ACTION_TOGGLE_BULB, F("Bulb")};
    case 0b011: return {ACTION_TEXT,        F("I'm Hungry")};
    case 0b100: return {ACTION_TOGGLE_FAN,  F("Fan")};
    case 0b101: return {ACTION_TEXT,        F("Happy")};
    case 0b110: return {ACTION_TEXT,        F("I'm Unwell")};
    case 0b111: return {ACTION_EMERGENCY,   F("Emergency")};
    default:    return {ACTION_NONE,        F("")};
  }
}

inline bool is_control_action(ActionType t) {
  return (t == ACTION_TOGGLE_BULB) || (t == ACTION_TOGGLE_FAN) || (t == ACTION_EMERGENCY);
}
