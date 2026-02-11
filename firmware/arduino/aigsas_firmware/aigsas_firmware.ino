#include <Arduino.h>
#include <EEPROM.h>
#include <LiquidCrystal.h>
#include <SoftwareSerial.h>

#include "config.h"
#include "filtering.h"
#include "gesture_map.h"
#include "relay_control.h"
#include "lcd_ui.h"
#include "gsm_sms.h"

// -----------------------------
// EEPROM layout
// -----------------------------
static const uint8_t EEPROM_MAGIC = 0xA7;
static const int EEPROM_MAGIC_ADDR = 0;
static const int EEPROM_DATA_ADDR  = 1; // start of payload

static inline uint16_t eeprom_read_u16(int addr) {
  uint16_t v = EEPROM.read(addr);
  v |= (uint16_t)EEPROM.read(addr + 1) << 8;
  return v;
}

static inline void eeprom_write_u16(int addr, uint16_t v) {
  EEPROM.update(addr, (uint8_t)(v & 0xFF));
  EEPROM.update(addr + 1, (uint8_t)((v >> 8) & 0xFF));
}

struct Calibration {
  uint16_t open_val[NUM_FLEX];
  uint16_t closed_val[NUM_FLEX];
  uint16_t checksum; // simple integrity check
};

static Calibration cal;

static uint16_t checksum_cal(const Calibration& c) {
  uint32_t s = 0;
  for (uint8_t i = 0; i < NUM_FLEX; i++) {
    s += c.open_val[i];
    s += c.closed_val[i];
  }
  return (uint16_t)(s & 0xFFFF);
}

static bool load_calibration(Calibration& out) {
  if (EEPROM.read(EEPROM_MAGIC_ADDR) != EEPROM_MAGIC) return false;

  int addr = EEPROM_DATA_ADDR;
  for (uint8_t i = 0; i < NUM_FLEX; i++) {
    out.open_val[i] = eeprom_read_u16(addr); addr += 2;
  }
  for (uint8_t i = 0; i < NUM_FLEX; i++) {
    out.closed_val[i] = eeprom_read_u16(addr); addr += 2;
  }
  out.checksum = eeprom_read_u16(addr); addr += 2;

  return out.checksum == checksum_cal(out);
}

static void save_calibration(const Calibration& in) {
  EEPROM.update(EEPROM_MAGIC_ADDR, EEPROM_MAGIC);
  int addr = EEPROM_DATA_ADDR;

  for (uint8_t i = 0; i < NUM_FLEX; i++) {
    eeprom_write_u16(addr, in.open_val[i]); addr += 2;
  }
  for (uint8_t i = 0; i < NUM_FLEX; i++) {
    eeprom_write_u16(addr, in.closed_val[i]); addr += 2;
  }
  eeprom_write_u16(addr, in.checksum); addr += 2;
}

// -----------------------------
// UI + peripherals
// -----------------------------
#if ENABLE_LCD
LcdUi ui(LCD_RS, LCD_EN, LCD_D4, LCD_D5, LCD_D6, LCD_D7);
#else
// stub
struct StubUi {
  void begin() {}
  void clear() {}
  void show_line1(const __FlashStringHelper*) {}
  void show_two_lines(const __FlashStringHelper*, const __FlashStringHelper*) {}
} ui;
#endif

SoftwareSerial gsmSerial(GSM_RX_PIN, GSM_TX_PIN);

#if ENABLE_RELAY
RelayChannel bulbRelay(BULB_RELAY_PIN, true);
RelayChannel fanRelay(FAN_RELAY_PIN, true);
#endif

static EMAFilter flexFilters[NUM_FLEX] = {
  EMAFilter(EMA_ALPHA), EMAFilter(EMA_ALPHA), EMAFilter(EMA_ALPHA)
};

// Gesture stability state
static uint8_t candidate_bits = 0xFF;
static uint32_t candidate_since_ms = 0;

static uint8_t last_fired_bits = 0xFF;
static uint32_t cooldown_until_ms = 0;

// Drift tracking (very simple)
static uint16_t last_open_like[NUM_FLEX] = {0,0,0};

static void capture_stage(const __FlashStringHelper* line1, const __FlashStringHelper* line2, uint16_t out_vals[NUM_FLEX]) {
  ui.show_two_lines(line1, line2);
  delay(800);

  const uint16_t N = 60;
  uint32_t sums[NUM_FLEX] = {0};

  // Give the user a short buffer time
  delay(600);

  for (uint16_t k = 0; k < N; k++) {
    for (uint8_t i = 0; i < NUM_FLEX; i++) {
      sums[i] += analogRead(FLEX_PINS[i]);
    }
    delay(10);
  }

  for (uint8_t i = 0; i < NUM_FLEX; i++) {
    out_vals[i] = (uint16_t)(sums[i] / N);
  }
}

static void run_calibration() {
  ui.show_two_lines(F("Calibration"), F("Starting..."));
  delay(800);

  capture_stage(F("Open hand"),  F("Hold steady"), cal.open_val);
  capture_stage(F("Close fist"), F("Hold steady"), cal.closed_val);

  cal.checksum = checksum_cal(cal);
  save_calibration(cal);

  ui.show_two_lines(F("Calibration"), F("Saved"));
  delay(1000);

  // Initialize drift baselines
  for (uint8_t i = 0; i < NUM_FLEX; i++) {
    last_open_like[i] = cal.open_val[i];
  }
}

static uint8_t compute_bits(uint16_t raw_adc[NUM_FLEX], float bend01[NUM_FLEX]) {
  uint8_t b = 0;
  for (uint8_t i = 0; i < NUM_FLEX; i++) {
    // Filter raw ADC
    float f = flexFilters[i].update((float)raw_adc[i]);
    raw_adc[i] = (uint16_t)f;

    bend01[i] = normalize_bend(raw_adc[i], cal.open_val[i], cal.closed_val[i]);
    uint8_t bit = (bend01[i] >= BEND_BIT_THRESHOLD) ? 1 : 0; // 1 = bent
    b |= (bit << (NUM_FLEX - 1 - i)); // sensor0 -> MSB
  }
  return b;
}

static void maybe_warn_drift(const uint16_t raw_adc[NUM_FLEX], const float bend01[NUM_FLEX]) {
  // If we're near "open" posture, track baseline shift.
  for (uint8_t i = 0; i < NUM_FLEX; i++) {
    if (bend01[i] < 0.15f) {
      // Update slowly
      last_open_like[i] = (uint16_t)((0.98f * last_open_like[i]) + (0.02f * raw_adc[i]));

      uint16_t ref = cal.open_val[i];
      uint16_t cur = last_open_like[i];
      uint16_t diff = (ref > cur) ? (ref - cur) : (cur - ref);

      if (diff > DRIFT_ADC_THRESHOLD) {
        ui.show_two_lines(F("Sensor drift"), F("Recalibrate"));
        delay(800);
        break;
      }
    }
  }
}

static void execute_action(uint8_t bits, const GestureAction& action) {
  ui.show_line1(action.text);

#if ENABLE_RELAY
  if (action.type == ACTION_TOGGLE_BULB) {
    bulbRelay.toggle();
    ui.show_two_lines(F("BULB"), bulbRelay.state_on ? F("ON") : F("OFF"));
  } else if (action.type == ACTION_TOGGLE_FAN) {
    fanRelay.toggle();
    ui.show_two_lines(F("FAN"), fanRelay.state_on ? F("ON") : F("OFF"));
  }
#endif

#if ENABLE_GSM
  if (action.type == ACTION_EMERGENCY) {
    gsm_send_sms(gsmSerial, EMERGENCY_NUMBER, EMERGENCY_MESSAGE);
    ui.show_two_lines(F("SMS sent to"), F("emergency #"));
  }
#endif

  Serial.print(F("gesture_bits="));
  Serial.print(bits, BIN);
  Serial.print(F(" action="));
  Serial.println((uint8_t)action.type);
}

void setup() {
  Serial.begin(SERIAL_BAUD);

  pinMode(CAL_BUTTON_PIN, INPUT_PULLUP);

#if ENABLE_LCD
  ui.begin();
  ui.show_two_lines(F("AIGSAS"), F("Booting..."));
#endif

#if ENABLE_RELAY
  bulbRelay.begin();
  fanRelay.begin();
#endif

#if ENABLE_GSM
  gsmSerial.begin(GSM_BAUD);
#endif

  bool ok = load_calibration(cal);

  // Force calibration if button pressed at boot or EEPROM missing
  bool force = (digitalRead(CAL_BUTTON_PIN) == LOW);

  if (!ok || force) {
    run_calibration();
  } else {
    ui.show_two_lines(F("Calibration"), F("Loaded"));
    delay(600);
    for (uint8_t i = 0; i < NUM_FLEX; i++) last_open_like[i] = cal.open_val[i];
  }

  ui.show_two_lines(F("Ready"), F("Show gesture"));
  delay(600);

  candidate_bits = 0xFF;
  last_fired_bits = 0xFF;
  cooldown_until_ms = 0;
}

void loop() {
  uint16_t raw_adc[NUM_FLEX];
  float bend01[NUM_FLEX];

  for (uint8_t i = 0; i < NUM_FLEX; i++) {
    raw_adc[i] = analogRead(FLEX_PINS[i]);
  }

  uint8_t bits = compute_bits(raw_adc, bend01);

#if STREAM_MODE
  // CSV: ms,raw0,raw1,raw2,b0,b1,b2,bits
  Serial.print(millis());
  for (uint8_t i = 0; i < NUM_FLEX; i++) {
    Serial.print(',');
    Serial.print(raw_adc[i]);
  }
  for (uint8_t i = 0; i < NUM_FLEX; i++) {
    Serial.print(',');
    Serial.print(bend01[i], 4);
  }
  Serial.print(',');
  Serial.println(bits);
  delay(25);
  return;
#endif

  maybe_warn_drift(raw_adc, bend01);

  // Candidate tracking
  uint32_t now = millis();
  if (bits != candidate_bits) {
    candidate_bits = bits;
    candidate_since_ms = now;
    return;
  }

  // Stability threshold depends on action type
  GestureAction action = gesture_from_bits(candidate_bits);
  uint32_t hold_ms = is_control_action(action.type) ? HOLD_MS_CONTROL : HOLD_MS_TEXT;

  if (now < cooldown_until_ms) return;
  if (candidate_bits == last_fired_bits) return;
  if ((now - candidate_since_ms) < hold_ms) return;

  // Fire
  execute_action(candidate_bits, action);
  last_fired_bits = candidate_bits;
  cooldown_until_ms = now + COOLDOWN_MS;
}
