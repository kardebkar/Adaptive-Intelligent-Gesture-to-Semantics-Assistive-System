import argparse
import csv
import time
from pathlib import Path

import serial

def main():
    ap = argparse.ArgumentParser(description="Collect labeled sensor data from Arduino Serial stream.")
    ap.add_argument("--port", required=True, help="Serial port (e.g., COM5 or /dev/ttyACM0)")
    ap.add_argument("--baud", type=int, default=9600)
    ap.add_argument("--label", required=True, help="Class label to assign to all rows in this capture")
    ap.add_argument("--out", required=True, help="Output CSV path")
    ap.add_argument("--seconds", type=int, default=20, help="Duration to record (seconds)")
    args = ap.parse_args()

    out_path = Path(args.out)
    out_path.parent.mkdir(parents=True, exist_ok=True)

    with serial.Serial(args.port, args.baud, timeout=1) as ser, out_path.open("w", newline="", encoding="utf-8") as f:
        writer = csv.writer(f)
        writer.writerow([
            "host_time", "device_ms",
            "raw0","raw1","raw2",
            "bend0","bend1","bend2",
            "bits",
            "label"
        ])

        t_end = time.time() + args.seconds
        print(f"Recording {args.seconds}s to {out_path} with label={args.label!r}")
        print("Press Ctrl+C to stop early.")

        while time.time() < t_end:
            line = ser.readline().decode(errors="ignore").strip()
            if not line:
                continue
            parts = line.split(",")
            if len(parts) < 1 + 3 + 3 + 1:
                continue

            # expected: ms,raw0,raw1,raw2,b0,b1,b2,bits
            try:
                device_ms = int(parts[0])
                raw = [int(parts[1]), int(parts[2]), int(parts[3])]
                bend = [float(parts[4]), float(parts[5]), float(parts[6])]
                bits = int(parts[7])
            except Exception:
                continue

            writer.writerow([time.time(), device_ms, *raw, *bend, bits, args.label])

    print("Done.")

if __name__ == "__main__":
    main()
