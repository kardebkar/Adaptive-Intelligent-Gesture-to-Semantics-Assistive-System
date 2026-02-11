#pragma once
#include <Arduino.h>

// -----------------------------
// Build-time feature flags
// -----------------------------
#define ENABLE_LCD   1
#define ENABLE_RELAY 1
#define ENABLE_GSM   1
#define STREAM_MODE  0   // 1 = stream sensor values over Serial for dataset collection

// -----------------------------
// Hardware configuration
// -----------------------------
static const uint8_t NUM_FLEX = 3;
static const uint8_t FLEX_PINS[NUM_FLEX] = {A0, A1, A2};

// Calibration button (active LOW)
static const uint8_t CAL_BUTTON_PIN = 8;

// Relay pins (ACTIVE LOW). Defaults are Arduino Mega pins.
// If using Arduino Uno, change to valid Uno pins (e.g., 8 and 9).
static const uint8_t BULB_RELAY_PIN = 24;
static const uint8_t FAN_RELAY_PIN  = 28;

// LCD pins (RS, EN, D4, D5, D6, D7)
static const uint8_t LCD_RS = 2;
static const uint8_t LCD_EN = 3;
static const uint8_t LCD_D4 = 4;
static const uint8_t LCD_D5 = 5;
static const uint8_t LCD_D6 = 6;
static const uint8_t LCD_D7 = 7;

// GSM serial pins (SoftwareSerial)
static const uint8_t GSM_RX_PIN = 9;   // Arduino receives on this pin (connect to GSM TX)
static const uint8_t GSM_TX_PIN = 10;  // Arduino transmits on this pin (connect to GSM RX)

// -----------------------------
// Serial speeds
// -----------------------------
static const uint32_t SERIAL_BAUD = 9600;
static const uint32_t GSM_BAUD    = 9600;

// -----------------------------
// Signal processing
// -----------------------------
// Exponential moving average smoothing factor (0..1). Higher = less smoothing.
static const float EMA_ALPHA = 0.25f;

// Gesture stability / safety timing
static const uint32_t HOLD_MS_TEXT    = 250;
static const uint32_t HOLD_MS_CONTROL = 600;
static const uint32_t COOLDOWN_MS     = 800;

// Normalized bend threshold for bit conversion (0=straight, 1=bent)
static const float BEND_BIT_THRESHOLD = 0.50f;

// Drift detection (optional). If the straight-hand baseline shifts too far, suggest recalibration.
static const uint16_t DRIFT_ADC_THRESHOLD = 80;   // ADC counts

// -----------------------------
// GSM (configure before use)
// -----------------------------
static const char EMERGENCY_NUMBER[] = "+91XXXXXXXXXX";
static const char EMERGENCY_MESSAGE[] =
  "Emergency: user requests assistance. (AIGSAS research prototype)";
