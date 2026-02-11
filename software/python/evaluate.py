import argparse
import glob
from pathlib import Path

import joblib
import numpy as np
import pandas as pd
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
    ap.add_argument("--data_glob", required=True)
    ap.add_argument("--model", required=True)
    ap.add_argument("--features", default="bend", choices=["bend", "bend+raw"])
    args = ap.parse_args()

    df = load_data(args.data_glob)
    df = df.dropna(subset=["label", "bend0", "bend1", "bend2"])

    if args.features == "bend":
        X = df[["bend0","bend1","bend2"]].to_numpy(dtype=float)
    else:
        X = df[["bend0","bend1","bend2","raw0","raw1","raw2"]].to_numpy(dtype=float)

    y = df["label"].astype(str).to_numpy()

    model = joblib.load(args.model)
    y_pred = model.predict(X)

    print(classification_report(y, y_pred, digits=4))
    print("Confusion matrix (rows=true, cols=pred):")
    labels = sorted(set(y) | set(y_pred))
    cm = confusion_matrix(y, y_pred, labels=labels)
    print("labels:", labels)
    print(cm)

if __name__ == "__main__":
    main()
