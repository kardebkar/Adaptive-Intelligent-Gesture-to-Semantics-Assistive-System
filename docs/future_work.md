# Future work (research direction)

## 1) Continuous sign recognition (sequence modeling)

Current: single static posture classes  
Next: decode sequences of gestures with temporal models:
- HMM or CRF baselines
- LSTM / GRU / Temporal CNN
- On-device streaming inference

## 2) Sensor fusion beyond flex + IMU

- Contact sensors (finger-to-palm)
- sEMG (forearm muscle activity) for richer intent
- Pressure sensors for grasp strength

## 3) Personalization without privacy loss

- On-device fine-tuning
- Federated learning (aggregate updates without raw data upload)

## 4) Robustness to glove placement

- Automatic alignment: detect baseline posture
- Domain adaptation across glove tightness and sensor placement

## 5) Human factors and accessibility

- User study: comfort, fatigue, learnability
- UI improvements: haptic feedback, audio, smartphone app
- Inclusive language and community co-design with signers

## 6) Safety certification pathway (if moving toward product)

- Electrical compliance for smart-home control
- Reliability testing, fail-safe design
- Documentation for assistive tech deployment

