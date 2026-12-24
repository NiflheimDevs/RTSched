# RTSched

A real-time scheduling simulator for a single-core processor, built in phases.

| Phase | What it does |
|---|---|
| **1** | Generates a random set of periodic tasks at a target utilization, analyzes it (hyperperiod, job count, EDF schedulability, cyclic-executive frame sizes) and saves it as a CSV file. |
| **2** | Schedules that task set with preemptive **EDF** over one hyperperiod. Writes the schedule (every execution segment), the idle intervals and a report with completions, deadline misses, preemptions, idle ratio and observed utilization. A Python script draws the Gantt chart. |

## Requirements

- A C++11 compiler: `g++` (tested with MinGW GCC 6.3 on Windows and GCC 13 on Linux)
- GNU make (`mingw32-make` on Windows)
- For the Gantt chart only: Python 3 with matplotlib (`python -m pip install matplotlib`)

## Build

From the repository folder:

```
mingw32-make          # Windows (PowerShell or cmd)
make                  # Linux
```

This produces `rtsched.exe` in the repository folder.

| Make target | What it does |
|---|---|
| `mingw32-make` | Build the program |
| `mingw32-make generate` | Phase 1: generate the standard set (seed 42) into `data/taskset.csv` |
| `mingw32-make simulate` | Phase 2: schedule `data/taskset.csv` with EDF and write the results into `data/` |
| `mingw32-make gantt` | Phase 2: draw `data/gantt.png` (whole hyperperiod) and `data/gantt_zoom.png` (ticks 0–120) |
| `mingw32-make run ARGS="..."` | Build, then run with your own arguments |
| `mingw32-make clean` | Delete the program |

The full flow is:

```
mingw32-make generate
mingw32-make simulate
mingw32-make gantt
```

> On Windows, run `make` from **PowerShell or cmd**. The `clean` target uses `cmd` syntax and does not work from Git Bash.

## Usage

```
rtsched generate [options]   generate a task set, print the report, save the CSV
rtsched analyze --in FILE    load a saved task set and print its report
rtsched simulate [options]   schedule a saved task set with EDF over one hyperperiod
rtsched help                 show the usage text
```

In PowerShell, start the program with `.\rtsched.exe`.

### `generate` options

| Option | Meaning | Default |
|---|---|---|
| `--n N` | Number of tasks (the project asks for at least 10) | 10 |
| `--u U` | Target utilization, 0 < U ≤ 1 | 0.60 |
| `--tol X` | Accepted difference \|U − target\| | 0.02 |
| `--tmin T` | Smallest period, in ticks | 20 |
| `--tmax T` | Largest period, in ticks | 100 |
| `--hyper-base H` | Periods are chosen among the divisors of H | 1200 |
| `--seed S` | Random seed, 0 … 4294967295 | current time |
| `--max-attempts K` | Give up after K attempts | 1000 |
| `--out FILE` | Where to save the task set | `data/taskset.csv` |

The seed is printed and saved in the CSV. Running again with the same seed and options gives exactly the same task set.

### `simulate` options

| Option | Meaning | Default |
|---|---|---|
| `--in FILE` | Task set to schedule | `data/taskset.csv` |
| `--dir DIR` | Folder for the output files (must exist) | `data` |

`simulate` writes three files into the folder:

| File | Contents |
|---|---|
| `schedule.csv` | One row per execution segment: `start,end,duration,task,job,status` (status `RUN` or `IDLE`; idle rows have `-` as task and job) |
| `idle.csv` | One row per idle interval: `start,end,duration` |
| `sim_report.txt` | Schedulability analysis, all statistics, the idle intervals and the full schedule table |

The screen shows the same report with only the first 10 rows of each table. Deadline misses do not count as an error: the exit code stays 0 and a `WARNING` line is printed.

### Gantt chart

```
python scripts/gantt.py --in data/schedule.csv --out data/gantt.png
python scripts/gantt.py --start 600 --end 720 --out data/gantt_600.png
```

`--start` and `--end` choose the time window (default: the whole hyperperiod). One row per task, plus a row for idle time.

### Exit codes

| Code | Meaning |
|---|---|
| 0 | Success |
| 1 | No valid task set found, or a file could not be read or written |
| 2 | Wrong usage (unknown option, invalid value) |

## Examples

**Standard set**

```
.\rtsched.exe generate --seed 42
```

```
seed = 42, attempts = 1

Task table (times in ticks)
  ID     C     T     D       U_i    share   jobs/H
   1     2    24    24    0.0833    13.6%       50
   2     1    30    30    0.0333     5.4%       40
   3     1    24    24    0.0417     6.8%       50
   4     1    20    20    0.0500     8.1%       60
   5     2    75    75    0.0267     4.3%       16
   6     8    60    60    0.1333    21.7%       20
   7     1    40    40    0.0250     4.1%       30
   8    11    80    80    0.1375    22.4%       15
   9     1    20    20    0.0500     8.1%       60
  10     1    30    30    0.0333     5.4%       40

Total utilization U = 0.6142
Hyperperiod H       = 1200
Jobs in H           = 381
EDF                 = schedulable (U <= 1)
Valid frame sizes   = 12

Saved to data/taskset.csv
```

**Other settings**

```
.\rtsched.exe generate --n 12 --u 0.65 --seed 7
.\rtsched.exe generate --u 0.60 --tol 0.01 --out data/set_tight.csv
```

**Analyze a saved set**

```
.\rtsched.exe analyze --in data/taskset.csv
```

**Schedule it with EDF**

```
.\rtsched.exe simulate
```

```
Algorithm           = preemptive EDF (ties: earlier release, then lower task id)
Task set U          = 0.6142
EDF test (D = T)    = U <= 1, schedulable
Hyperperiod H       = 1200

Jobs                = 381
Completed           = 381
Deadline misses     = 0
Preemptions         = 26
Busy time           = 737
Idle time           = 463
Idle ratio          = 38.58 %
Observed U          = 0.6142

Idle intervals (82)
   start     end  duration
      36      40         4
      43      48         5
  ...

Schedule (489 segments)
   start     end    task     job  status
       0       1       4       0  RUN
       1       2       9       0  RUN
  ...

Wrote data/schedule.csv, data/idle.csv, data/sim_report.txt
```

**An overloaded set (U = 1.25) shows the miss detection**

```
.\rtsched.exe simulate --in data/overload.csv --dir out
  ...
  Deadline misses     = 2
  WARNING: 2 deadline miss(es)
```

**Errors**

```
.\rtsched.exe generate --n 30 --u 0.1 --max-attempts 20
  rejected 20x: periods too short (U too high even with C=1)
  error: no valid task set found. Try another seed, a lower --u or a larger --tol.

.\rtsched.exe generate --u abc
  error: --u got an invalid value 'abc'
```

## Task set file (CSV)

```
# RTSched task set
# seed=42
# n=10
# u_target=0.6
# tolerance=0.02
# t_min=20
# t_max=100
# hyper_base=1200
# attempts=1
id,offset,C,T,D,U
1,0,2,24,24,0.083333
2,0,1,30,30,0.033333
...
```

- `#` lines record the settings used, so the set can be regenerated.
- Columns: task id, offset O, execution time C, period T, relative deadline D, utilization U = C/T. All times are in ticks.
- `analyze` reads the first five columns and recomputes U.

## How a task set is generated

Each attempt:

1. Picks n periods at random among the divisors of `--hyper-base` that lie in [tmin, tmax]. For 1200 these are 20, 24, 25, 30, 40, 48, 50, 60, 75, 80 and 100, so the hyperperiod is at most 1200 ticks.
2. Rejects the attempt if Σ 1/Tᵢ > target + tol, because U would be too high even with every Cᵢ = 1.
3. Splits the target utilization into U₁ … Uₙ with UUniFast (Bini & Buttazzo, 2005).
4. Sets Cᵢ = round(Uᵢ · Tᵢ), with 1 ≤ Cᵢ ≤ Tᵢ, Dᵢ = Tᵢ and Oᵢ = 0.
5. Changes single Cᵢ by ±1 until |U − target| ≤ tol.
6. Keeps the set only if it is schedulable under EDF (U ≤ 1).

Failed attempts are counted by reason and printed.

## How the EDF simulation works

1. All jobs of one hyperperiod are created: job k of task i is released at rᵢ,ₖ = Oᵢ + k·Tᵢ and has the absolute deadline dᵢ,ₖ = rᵢ,ₖ + Dᵢ.
2. The simulation is event-driven. At each step it releases the jobs whose time has come, picks the ready job with the earliest absolute deadline, and runs it until it finishes or the next job is released, whichever comes first.
3. Ties on the deadline go to the job released earlier, then to the lower task id, so the schedule is deterministic.
4. Every stretch of running or idling is recorded as a segment [start, end). A job that is preempted has several segments.
5. A preemption is counted when a different job takes over while the previous one still has work left.
6. A job that finishes after its deadline, or is still unfinished at H, counts as a deadline miss.

With Dᵢ = Tᵢ, EDF meets every deadline exactly when U ≤ 1, and every generated set has U ≤ 1. The observed utilization (busy time / H) therefore equals the task set's U.

## Project layout

```
include/            headers (.hpp), one folder per module
src/                code (.cpp), same folders
  main.cpp          calls the command-line interface
  app/              command-line interface (generate, analyze, help)
  model/            Task, total utilization
  util/             random number generator (xorshift32), gcd / lcm / hyperperiod
  generator/        UUniFast, period selection, task generator
  analysis/         EDF test, cyclic-executive frame sizes, full analysis
  model/Job         jobs of one hyperperiod (Phase 2)
  sim/              EDF simulator and statistics (Phase 2)
  io/               CSV save/load, Phase 1 report, schedule/idle CSV and Phase 2 report
scripts/gantt.py    Gantt chart from schedule.csv (Phase 2)
data/               task sets and simulation output
Makefile
```

## Model assumptions

- One processor core, no migration.
- Preemptive, job-level scheduling (EDF).
- Independent tasks: no shared resources, blocking or precedence constraints, and no OS overhead.
- All times are positive integers in ticks.
- Base set: Dᵢ = Tᵢ and Oᵢ = 0.
