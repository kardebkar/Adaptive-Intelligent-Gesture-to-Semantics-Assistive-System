import argparse
import json
from pathlib import Path

import joblib
import numpy as np

HEADER_TEMPLATE = """#pragma once
// Auto-generated from scikit-learn LogisticRegression
// Use at your own risk; verify numerical behavior on your MCU.

#include <Arduino.h>
#include <avr/pgmspace.h>

static const int AIGSAS_N_CLASSES  = {n_classes};
static const int AIGSAS_N_FEATURES = {n_features};

static const float AIGSAS_COEF[AIGSAS_N_CLASSES][AIGSAS_N_FEATURES] PROGMEM = {{
{coef_rows}
}};

static const float AIGSAS_INTERCEPT[AIGSAS_N_CLASSES] PROGMEM = {{
{intercepts}
}};

static const char AIGSAS_LABELS[AIGSAS_N_CLASSES][32] PROGMEM = {{
{labels}
}};

inline int aigsas_argmax_linear(const float* x) {{
  int best = 0;
  float best_score = -1e30f;

  for (int c = 0; c < AIGSAS_N_CLASSES; c++) {{
    float score = 0.0f;
    for (int j = 0; j < AIGSAS_N_FEATURES; j++) {{
      float w = pgm_read_float(&AIGSAS_COEF[c][j]);
      score += w * x[j];
    }}
    score += pgm_read_float(&AIGSAS_INTERCEPT[c]);

    if (score > best_score) {{
      best_score = score;
      best = c;
    }}
  }}
  return best;
}}
"""

def fmt_float(v: float) -> str:
    # Compact, consistent formatting
    return f"{v:.8g}"

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--model", required=True, help="Path to model.pkl")
    ap.add_argument("--labels", required=True, help="Path to labels.json")
    ap.add_argument("--out", required=True, help="Output header path, e.g. firmware/model.h")
    args = ap.parse_args()

    model = joblib.load(args.model)
    labels = json.loads(Path(args.labels).read_text(encoding="utf-8"))["classes"]

    coef = np.asarray(model.coef_, dtype=float)
    intercept = np.asarray(model.intercept_, dtype=float)

    n_classes, n_features = coef.shape

    coef_rows = []
    for c in range(n_classes):
      row = ", ".join(fmt_float(x) for x in coef[c])
      coef_rows.append(f"  {{{row}}}")

    intercepts = ", ".join(fmt_float(x) for x in intercept)

    label_rows = []
    for lab in labels:
      s = lab[:31]  # truncate
      label_rows.append(f"  \"{s}\"")
    labels_block = ",\n".join(label_rows)

    header = HEADER_TEMPLATE.format(
      n_classes=n_classes,
      n_features=n_features,
      coef_rows=",\n".join(coef_rows),
      intercepts=intercepts,
      labels=labels_block,
    )

    out_path = Path(args.out)
    out_path.parent.mkdir(parents=True, exist_ok=True)
    out_path.write_text(header, encoding="utf-8")
    print(f"Wrote {out_path}")

if __name__ == "__main__":
    main()
