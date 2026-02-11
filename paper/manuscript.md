# Adaptive Intelligent Gesture-to-Semantics Assistive System (AIGSAS)

## Abstract
(Write a 150–250 word abstract. Avoid prevalence numbers unless you cite sources.)

## 1. Introduction
- Motivation: communication barriers for people with speech/hearing disabilities
- Limitations of rule-based gesture gloves
- Why drift-aware calibration and safety constraints matter
- Contributions:
  1) Self-calibration + drift-aware sensing
  2) Uncertainty-aware output + safety FSM for appliance control
  3) Reproducible dataset + ML training/evaluation pipeline
  4) Open-source artifact

## 2. Related Work
- Instrumented gloves (flex/contact/IMU)
- Vision-based sign recognition
- sEMG-based recognition
- Assistive smart-home interfaces
- Edge ML for wearables

## 3. System Overview
- Hardware: sensors, MCU, LCD, GSM, relay module
- Software: firmware loop, data streaming, ML pipeline
- Safety principles

## 4. Methods
### 4.1 Calibration and Normalization
- Open/closed posture capture
- EEPROM storage
- Normalized bend fraction
- Drift check heuristic

### 4.2 Feature Extraction
- Bend features
- Derivative / stability
- Optional IMU fusion

### 4.3 Classification
- Baseline threshold mapping (B0)
- Calibrated threshold mapping (B1)
- Logistic regression / random forest (B2)
- Optional IMU extension (B3)

### 4.4 Safety FSM for Control Gestures
- hold-to-trigger
- cooldown
- confirmation window

## 5. Dataset and Protocol
- Participant recruitment and consent
- Gestures/classes and repetitions
- Cross-session recordings
- Anonymization approach

## 6. Experiments
- Within-user
- Cross-session
- Cross-user
- Drift stress test
- Safety test for accidental toggles

## 7. Results
- Accuracy + macro F1
- Confusion matrices
- Ablation: calibration vs none, ML vs thresholds, IMU vs no IMU
- Latency measurements

## 8. Discussion
- Where the system works well
- Failure modes (gesture similarity, placement, fatigue)
- Ethical considerations
- Limitations

## 9. Conclusion
- Summary of findings
- Next steps toward continuous sign recognition and clinical validation

## Acknowledgments

## References
(Use `references.bib`)
