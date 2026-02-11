#pragma once
#include <Arduino.h>
#include <SoftwareSerial.h>

inline void gsm_send_sms(SoftwareSerial& gsm, const char* number, const char* message) {
  // Basic SIM900-class AT sequence.
  // Note: timings depend on module/network; adjust delays if needed.
  gsm.println(F("AT"));
  delay(500);

  gsm.println(F("AT+CMGF=1")); // text mode
  delay(500);

  gsm.print(F("AT+CMGS=\""));
  gsm.print(number);
  gsm.println(F("\""));
  delay(500);

  gsm.print(message);
  delay(200);

  gsm.write((char)26); // CTRL+Z
  delay(3000);
}
