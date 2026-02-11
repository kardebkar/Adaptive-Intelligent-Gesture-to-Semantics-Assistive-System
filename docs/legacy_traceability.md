# Legacy traceability

This repository is derived from an earlier prototype report (see `legacy/PROJECT_REPORT_group1.pdf`) and a draft paper (`legacy/draft_format.doc`).

Elements retained (as baseline):
- 3 flex sensors used as inputs (A0–A2)
- 8 gesture combinations mapping to 6 phrases + 2 control actions
- LCD as output
- GSM SIM900A for emergency SMS
- Relay-based control of fan and bulb

Known limitations recorded in the legacy report:
- Flex sensor lifecycle and drift (accuracy shifts with repeated bending)

AIGSAS adds:
- Per-user calibration stored in EEPROM
- Filtering + normalization
- Drift check heuristic
- Safety state machine for appliance toggles
- Reproducible dataset + ML pipeline
