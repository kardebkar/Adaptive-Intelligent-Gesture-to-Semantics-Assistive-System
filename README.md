# AIGSAS: Adaptive Intelligent Gesture-to-Semantics Assistive System

Wearable sign-gesture interpretation + safe smart-environment control, built as a reproducible research platform.

This repository is a rethought, research-grade evolution of an earlier Arduino + flex-sensor prototype (3 flex sensors on A0–A2, LCD output, GSM SIM900A SMS, relay control for fan/bulb, and an 8-gesture mapping) described in the included legacy report. The legacy design also notes sensor drift / lifecycle limitations of flex sensors (accuracy changes with repeated bending). See `legacy/` for the original documentation.

## What makes this version publishable (not just “works on my bench”)

1) **Self-calibrating + drift-aware sensing**
- Per-user calibration (open hand / closed hand) stored in EEPROM
- Runtime drift checks to detect baseline shift and request recalibration
- Filtering + normalized features so models generalize across sessions

2) **Uncertainty-aware output and safe appliance control**
- Control actions require a “hold” + optional confirmation window
- A small state machine prevents accidental toggles (critical for safety)

3) **Reproducible ML pipeline**
- Serial data capture → dataset CSV → training → evaluation → export model
- Clear dataset protocol and evaluation plan (cross-user, cross-session)

4) **Extensible multimodal roadmap**
- Optional IMU features (MPU6050 class) to capture wrist/orientation
- Upgrade path to TinyML / TFLite Micro on MCU-class hardware

## Repository structure

```
.
├── README.md
├── LICENSE
├── CITATION.cff
├── docs/
│   ├── project_overview.md
│   ├── hardware.md
│   ├── safety.md
│   ├── dataset_protocol.md
│   ├── evaluation_plan.md
│   ├── future_work.md
│   └── diagrams.md
├── firmware/
│   └── arduino/
│       └── aigsas_firmware/
│           ├── aigsas_firmware.ino
│           ├── config.h
│           ├── gesture_map.h
│           ├── filtering.h
│           ├── relay_control.h
│           ├── lcd_ui.h
│           └── gsm_sms.h
├── software/
│   └── python/
│       ├── requirements.txt
│       ├── collect_serial.py
│       ├── train_classifier.py
│       ├── evaluate.py
│       └── export_model_header.py
├── data/
│   └── README.md
├── paper/
│   ├── README.md
│   ├── manuscript.md
│   └── references.bib
└── legacy/
    ├── PROJECT_REPORT_group1.pdf
    └── draft_format.doc
```

## Quickstart

### A) Hardware bring-up (firmware only)

1. Assemble the flex sensor voltage dividers (see `docs/hardware.md`).
2. Flash the firmware:
   - Open `firmware/arduino/aigsas_firmware/aigsas_firmware.ino` in Arduino IDE
   - Select your board (Mega recommended for the default relay pins)
3. On first boot, calibration will run automatically (or press the CAL button).

### B) Dataset collection (recommended for publication)

1. Install Python deps:
   - `pip install -r software/python/requirements.txt`
2. Stream raw features over Serial from the firmware (set `STREAM_MODE` in `config.h`)
3. Collect labeled data:
   - `python software/python/collect_serial.py --port COM5 --label HELP --out data/help_session.csv`
4. Train + evaluate:
   - `python software/python/train_classifier.py --data_glob "data/*.csv" --out_dir artifacts/`
   - `python software/python/evaluate.py --data_glob "data/*.csv" --model artifacts/model.pkl`

## Safety notice (read before wiring mains)

This repository includes relay-based appliance control examples. If you connect AC mains (120/230V), use a properly rated relay module, enclosure, fusing, isolation, strain relief, and follow local electrical code. If unsure, do not connect mains. See `docs/safety.md`.

## License

MIT (see `LICENSE`)

## How to cite

If you use this repo in academic work, see `CITATION.cff`.
