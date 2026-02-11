# Data folder

This folder is where you can store collected CSV sessions.

Recommended:
- Keep raw participant data private if it contains sensitive information.
- Commit only small, anonymized samples.

CSV schema (from collect_serial.py):
- host_time
- device_ms
- raw0, raw1, raw2
- bend0, bend1, bend2
- bits
- label

To collect:
1) Enable STREAM_MODE in firmware (`config.h`)
2) Flash firmware
3) Run:
   `python software/python/collect_serial.py --port COM5 --label HELP --out data/u01_s01_help.csv --seconds 20`
