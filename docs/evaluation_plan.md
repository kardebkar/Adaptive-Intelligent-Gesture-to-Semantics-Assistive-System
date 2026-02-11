# Evaluation plan

## Baselines

B0: Static threshold mapping (binary posture bits)  
B1: Calibrated + normalized threshold mapping  
B2: ML classifier (logistic regression / random forest) trained on normalized features  
B3 (optional): ML + IMU features  

## Core experiments

E1: Cross-session robustness  
- Train on session 1, test on session 2 (same user)

E2: Cross-user generalization  
- Leave-one-subject-out evaluation

E3: Drift stress test  
- Run N repeated bend cycles, measure accuracy decay
- Evaluate drift detection + recalibration prompts

E4: Safety evaluation for appliance control  
- Induce near-miss gestures / ambiguous postures
- Measure false toggles with and without hold/confirm logic

## Reporting

- Confusion matrix per experiment
- Macro F1 (recommended for class imbalance)
- Latency breakdown:
  - sensing + filtering
  - classification
  - output action

## Statistical testing

- Paired t-test or Wilcoxon signed-rank (B0 vs B1, B1 vs B2)
- Report effect size (Cohen’s d) and confidence intervals

