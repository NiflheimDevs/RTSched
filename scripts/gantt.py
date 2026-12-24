"""Draw a Gantt chart from the schedule.csv written by rtsched.

Usage:
    python scripts/gantt.py --in data/schedule.csv --out data/gantt.png
    python scripts/gantt.py --start 0 --end 120 --out data/gantt_zoom.png
"""

import argparse
import csv

import matplotlib
matplotlib.use("Agg")          # draw to a file, no window needed
import matplotlib.pyplot as plt


def read_schedule(path):
    """Returns a list of (start, end, task) where task is None for idle."""
    segments = []
    with open(path, newline="") as f:
        for row in csv.DictReader(f):
            start, end = int(row["start"]), int(row["end"])
            task = None if row["status"] == "IDLE" else int(row["task"])
            segments.append((start, end, task))
    return segments


def main():
    parser = argparse.ArgumentParser(description="Gantt chart of an RTSched schedule")
    parser.add_argument("--in", dest="infile", default="data/schedule.csv")
    parser.add_argument("--out", default="data/gantt.png")
    parser.add_argument("--start", type=int, default=0, help="first tick to show")
    parser.add_argument("--end", type=int, default=None, help="last tick to show (default: H)")
    args = parser.parse_args()

    segments = read_schedule(args.infile)
    H = segments[-1][1]                     # the last segment ends at the hyperperiod
    end = args.end if args.end is not None else H

    tasks = sorted({task for _, _, task in segments if task is not None})
    rows = tasks + ["Idle"]                 # one row per task, idle on the bottom row
    row_of = {task: i for i, task in enumerate(tasks)}
    row_of[None] = len(tasks)

    colors = plt.get_cmap("tab10")
    width = max(8, min(40, (end - args.start) / 30))   # wider figure for longer ranges
    fig, ax = plt.subplots(figsize=(width, 0.45 * len(rows) + 1.5))

    for start, stop, task in segments:
        if stop <= args.start or start >= end:
            continue                        # outside the window
        y = row_of[task]
        color = "#BBBBBB" if task is None else colors((task - 1) % 10)
        ax.broken_barh([(start, stop - start)], (y - 0.4, 0.8),
                       facecolors=color, edgecolor="black", linewidth=0.3)

    ax.set_yticks(range(len(rows)))
    ax.set_yticklabels(["T%d" % t for t in tasks] + ["Idle"])
    ax.invert_yaxis()                       # T1 at the top
    ax.set_xlim(args.start, end)
    ax.set_xlabel("time (ticks)")
    ax.set_title("EDF schedule, ticks %d-%d (H = %d)" % (args.start, end, H))
    ax.grid(axis="x", linestyle=":", linewidth=0.5)

    fig.tight_layout()
    fig.savefig(args.out, dpi=150)
    print("Saved", args.out)


if __name__ == "__main__":
    main()