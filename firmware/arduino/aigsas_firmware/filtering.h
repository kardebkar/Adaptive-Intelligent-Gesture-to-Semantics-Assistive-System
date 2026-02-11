#pragma once
#include <Arduino.h>

struct EMAFilter {
  float alpha;
  float y;
  bool initialized;

  EMAFilter(float a = 0.2f) : alpha(a), y(0.0f), initialized(false) {}

  float update(float x) {
    if (!initialized) {
      y = x;
      initialized = true;
      return y;
    }
    y = alpha * x + (1.0f - alpha) * y;
    return y;
  }
};

inline float clamp01(float v) {
  if (v < 0.0f) return 0.0f;
  if (v > 1.0f) return 1.0f;
  return v;
}

// Normalize raw ADC using (open_val, closed_val).
// Returns bend fraction where 0 = open/straight, 1 = closed/bent.
inline float normalize_bend(uint16_t raw, uint16_t open_val, uint16_t closed_val) {
  if (open_val == closed_val) return 0.0f;

  if (closed_val > open_val) {
    return clamp01((float)(raw - open_val) / (float)(closed_val - open_val));
  } else {
    // Inverted response (common with flex sensor voltage divider)
    return clamp01((float)(open_val - raw) / (float)(open_val - closed_val));
  }
}
