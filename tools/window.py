#!/usr/bin/env python3
"""Cut one labelled logger session (CSV) into fixed-size windows.

Rows with no label are dropped, and so is everything within --trim-ms of a label
change or a timing gap, so the seconds spent switching motion never reach a
window. Windows lie wholly inside one run of a single label. Each session is
one output file; assign whole files to train, validation or test, never windows.
"""
import argparse
import csv
import statistics
import sys

import numpy as np

CHANNEL_PREFIXES = ("accel_", "gyro_")
GAP_FACTOR = 1.5


def read_session(path):
    with open(path, newline="") as f:
        reader = csv.DictReader(f)
        chans = [c for c in reader.fieldnames if c.startswith(CHANNEL_PREFIXES)]
        if not chans or "label" not in reader.fieldnames:
            sys.exit(f"{path}: needs accel_/gyro_ columns and a label column")
        rows = list(reader)
    t = np.array([int(r["t_ms"]) for r in rows])
    x = np.array([[float(r[c]) for c in chans] for r in rows], dtype=np.float32)
    labels = [r["label"] for r in rows]
    return chans, t, x, labels


def runs(t, labels, trim_ms):
    """Yield (label, start, stop) row ranges of one label, trimmed at both ends."""
    step = statistics.median(b - a for a, b in zip(t, t[1:]) if b > a)
    cuts = [0] + [i for i in range(1, len(t))
                  if labels[i] != labels[i - 1] or t[i] - t[i - 1] > GAP_FACTOR * step] + [len(t)]
    for a, b in zip(cuts, cuts[1:]):
        if not labels[a]:
            continue
        lo, hi = a, b
        while lo < hi and t[lo] - t[a] < trim_ms:
            lo += 1
        while hi > lo and t[b - 1] - t[hi - 1] < trim_ms:
            hi -= 1
        yield labels[a], lo, hi


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("csv")
    ap.add_argument("-o", "--out", required=True, help="output .npz")
    ap.add_argument("--size", type=int, default=64, help="samples per window")
    ap.add_argument("--hop", type=int, default=32, help="samples between window starts")
    ap.add_argument("--trim-ms", type=int, default=1000)
    args = ap.parse_args()

    chans, t, x, labels = read_session(args.csv)
    wins, ys = [], []
    for name, lo, hi in runs(t, labels, args.trim_ms):
        for s in range(lo, hi - args.size + 1, args.hop):
            wins.append(x[s:s + args.size])
            ys.append(name)

    if not wins:
        sys.exit("no windows: session too short or unlabelled")
    classes = sorted(set(ys))
    y = np.array([classes.index(c) for c in ys], dtype=np.int8)
    np.savez(args.out, x=np.stack(wins), y=y, classes=np.array(classes), channels=np.array(chans),
             step_ms=statistics.median(b - a for a, b in zip(t, t[1:]) if b > a))
    print(f"{args.csv}: {len(wins)} windows of {args.size} x {len(chans)} channels")
    for i, c in enumerate(classes):
        print(f"  {c}: {int((y == i).sum())}")


if __name__ == "__main__":
    main()
