# Safety

This repository includes examples that can switch appliances using relays. That can involve dangerous voltages.

## Hard rules

- Do NOT touch exposed mains wiring.
- Do NOT prototype mains wiring on a breadboard.
- Use an enclosure rated for mains.
- Use fuses and strain relief.
- Use opto-isolated relay modules where possible.
- Ensure clear separation between low-voltage (MCU) and high-voltage (mains).
- If you are not trained/authorized to work with mains electricity, do not connect mains. Use low-voltage loads for demos.

## Behavioral safety (software)

Even when hardware is safe, accidental activation is a real risk.

The firmware uses:
- Hold-to-trigger for control gestures
- Confirmation windows for toggles
- Cooldown timers

You can strengthen safety by:
- Requiring a physical enable switch
- Requiring double-confirm gestures for all appliance actions
- Adding a watchdog and a fail-safe default state (OFF)

## Medical / assistive device disclaimer

This system is a research prototype and is not certified as a medical device.
Do not rely on it as the only method to request emergency assistance.

