# Dataset collection protocol

A peer-reviewed paper needs a dataset protocol that is reproducible and ethically sound.

## Participants

- Minimum for pilot: 5–10 participants
- Better: 20+ participants
- Mix of glove sizes, finger lengths, and signing styles

Collect:
- Age range (bins), handedness (left/right), glove size
- Session ID, date, device version

Avoid collecting personally identifying information unless required and approved.

## Gestures / classes

Start small (8–12 classes):
- “I am well”
- “Need help”
- “Emergency”
- “Hungry”
- “Happy”
- “Unwell”
- “Bulb toggle”
- “Fan toggle”

Then scale.

## Recording procedure (per participant)

1) Fit glove
2) Run calibration (open hand, closed hand)
3) For each gesture class:
   - Record 20–30 repetitions
   - Include natural variation (speed, slight rotations)
4) Record at least 2 sessions on different days (cross-session test)

## Labeling

Use the provided script:

`python software/python/collect_serial.py --port COM5 --label HELP --out data/u01_s01_help.csv`

Recommended metadata fields in filename:
- user id (u01)
- session id (s01)
- class label

## Train / test splits

Report at least:
- Within-user split (train/test same user)
- Cross-user split (leave-one-subject-out)
- Cross-session split (train day 1, test day 2)

## Metrics to report

- Accuracy + macro F1
- Confusion matrix
- Latency (ms)
- Power draw (mA) if possible

