# Hardware guide

## Recommended reference build

- MCU: Arduino Mega 2560 (default relay pins in firmware)
- Flex sensors: 3 (minimum) or 5 (better coverage)
- LCD: 16x2 (HD44780 compatible)
- GSM module: SIM900A class (UART AT commands)
- Relay module: opto-isolated 5V relay module (rated for load)
- Power: stable 5V for MCU/LCD, appropriate supply for GSM module (often 12V/2A; verify your board)

> Note: Many SIM900A boards require more peak current than Arduino 5V can provide.
> Use the module’s recommended supply.

## Flex sensor wiring (per sensor)

Each flex sensor is read as an analog voltage using a divider:

- One end of flex sensor → +5V
- Other end of flex sensor → analog input (A0/A1/A2/...)
- From analog input → 10k resistor → GND

This matches the legacy prototype approach (flex sensors into A0–A2 via 10k resistors).

## Default firmware pin map (Arduino Mega)

- Flex sensors: A0, A1, A2
- LCD (4-bit mode): pins defined in `config.h`
- Relay control:
  - BULB_RELAY_PIN = 24
  - FAN_RELAY_PIN  = 28
- Calibration button: CAL_BUTTON_PIN = 8 (pull-up)
- GSM UART: SoftwareSerial pins defined in `config.h`

If you use Arduino Uno, change relay pins to valid Uno digital pins.

## Bill of materials (starter)

- 1x Arduino Mega 2560
- 3x Flex sensors
- 3x Resistors 10k (1/4W)
- 1x LCD 16x2 + potentiometer for contrast
- 1x GSM SIM900A module + antenna + SIM
- 1x 5V relay module (2-channel recommended)
- Hook-up wire / breadboard / proto PCB
- Optional: MPU6050 IMU module

