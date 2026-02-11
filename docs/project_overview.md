# Project overview

## Motivation

Many gesture-glove projects stop at “threshold rules + demo phrases”. That is useful as a prototype, but it fails in real deployment because:

- Flex sensors drift over time and vary across users (fit, finger length, glove tension)
- The same user produces different sensor values across sessions (fatigue, placement)
- Appliance control needs explicit safety constraints (avoid accidental toggles)
- Peer-reviewed publication requires dataset, baselines, evaluation, and reproducibility

The legacy prototype included in this repo already demonstrates feasibility using flex sensors, an Arduino MCU, LCD output, GSM SMS, and relay-based control. It also notes flex sensor accuracy changes with repeated bending, motivating drift-aware calibration.

AIGSAS reframes the glove as a **research platform**: self-calibrating sensing + uncertainty-aware outputs + reproducible data/ML pipeline.

---

## Research questions (journal-ready)

RQ1: Does per-user calibration + normalized features improve cross-session accuracy vs. fixed thresholds?

RQ2: Does drift detection + recalibration prompts reduce performance decay across repeated bending cycles?

RQ3: Do safety constraints (hold-to-confirm, confirmation windows) reduce unsafe appliance toggles without harming usability?

RQ4 (optional): Does adding IMU features (orientation) improve recognition for gestures with similar finger posture?

---

## Hypotheses

H1: Calibration + normalization increases cross-session F1 by ≥10% relative to static thresholds.

H2: Drift detection reduces “silent failure” sessions (accuracy collapse) by ≥50%.

H3: Safety state machine reduces false toggles to near-zero with <15% added interaction time.

---

## Proposed method

### 1) Sensing + preprocessing
- Voltage divider per flex sensor
- Filtering (EMA / median)
- Calibration stored in EEPROM: (min, max) per sensor
- Normalize to [0, 1] bend fraction

### 2) Features
Baseline (fast):
- Binary posture bits (threshold on normalized bend)

ML-ready:
- Normalized bend values
- Derivatives (Δbend)
- Hold duration
- (Optional) IMU pitch/roll features

### 3) Classification
Baseline:
- Rule-based mapping (8 combos for 3 sensors)

Improved:
- Logistic regression / random forest (offline training)
- Export weights to MCU (header file) for on-device inference

### 4) Output + safety
- LCD output for phrases
- Appliance control with hold-to-confirm and optional confirm gesture
- GSM SMS alert for emergency phrase

---

## Deliverables for a publication

1) Open-source firmware + software
2) Dataset collection protocol
3) Evaluation plan with baselines, ablations, and metrics
4) Paper draft and BibTeX scaffold
5) Safety and ethics documentation

