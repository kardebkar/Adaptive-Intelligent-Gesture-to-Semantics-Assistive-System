import argparse
import glob
import json
from pathlib import Path

import joblib
import numpy as np
import pandas as pd
from sklearn.linear_model import LogisticRegression
from sklearn.preprocessing import LabelEncoder
from sklearn.model_selection import StratifiedKFold, cross_val_predict
from sklearn.metrics import classification_report, confusion_matrix

def load_data(pattern: str) -> pd.DataFrame:
    paths = sorted(glob.glob(pattern))
    if not paths:
        raise SystemExit(f"No files match: {pattern}")
    dfs = []
    for p in paths:
        df = pd.read_csv(p)
        df["source_file"] = p
        dfs.append(df)
    return pd.concat(dfs, ignore_index=True)

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--data_glob", required=True, help='Glob for CSV files, e.g. "data/*.csv"')
    ap.add_argument("--out_dir", default="artifacts", help="Where to write model + reports")
    ap.add_argument("--features", default="bend", choices=["bend", "bend+raw"], help="Feature set")
    args = ap.parse_args()

    out_dir = Path(args.out_dir)
    out_dir.mkdir(parents=True, exist_ok=True)

    df = load_data(args.data_glob)

    # Basic cleaning
    df = df.dropna(subset=["label", "bend0", "bend1", "bend2"])
    if args.features == "bend":
        X = df[["bend0","bend1","bend2"]].to_numpy(dtype=float)
    else:
        X = df[["bend0","bend1","bend2","raw0","raw1","raw2"]].to_numpy(dtype=float)

    y_text = df["label"].astype(str).to_numpy()

    le = LabelEncoder()
    y = le.fit_transform(y_text)

    # Model (export-friendly baseline)
    model = LogisticRegression(
        max_iter=2000,
        multi_class="multinomial",
        solver="lbfgs"
    )

    # Cross-validated predictions for honest report
    cv = StratifiedKFold(n_splits=5, shuffle=True, random_state=42)
    y_pred = cross_val_predict(model, X, y, cv=cv)

    report = classification_report(y, y_pred, target_names=list(le.classes_), digits=4)
    cm = confusion_matrix(y, y_pred)

    # Fit final model on full data
    model.fit(X, y)

    joblib.dump(model, out_dir / "model.pkl")
    (out_dir / "labels.json").write_text(json.dumps({"classes": list(le.classes_)}, indent=2), encoding="utf-8")
    (out_dir / "report.txt").write_text(report, encoding="utf-8")
    (out_dir / "confusion_matrix.csv").write_text(
        "\n".join([",".join(map(str, row)) for row in cm]),
        encoding="utf-8"
    )

    print("Saved:")
    print(f"  {out_dir / 'model.pkl'}")
    print(f"  {out_dir / 'labels.json'}")
    print(f"  {out_dir / 'report.txt'}")
    print(f"  {out_dir / 'confusion_matrix.csv'}")
    print("\nReport:\n")
    print(report)

if __name__ == "__main__":
    main()
