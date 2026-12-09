# RTSched

A real-time scheduling simulator for a single-core processor, built in phases.

**Phase 1** is a console program that generates a random set of periodic tasks at a target utilization. It then analyzes the set (hyperperiod, job count, EDF schedulability, cyclic-executive frame sizes) and saves it as a CSV file for the later phases to use.

## Requirements

- A C++11 compiler: `g++` (tested with MinGW GCC 6.3 on Windows and GCC 13 on Linux)
- GNU make (`mingw32-make` on Windows)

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
| `mingw32-make generate` | Build, then generate the standard set (seed 42) |
| `mingw32-make run ARGS="..."` | Build, then run with your own arguments |
| `mingw32-make clean` | Delete the program |

> On Windows, run `make` from **PowerShell or cmd**. The `clean` target uses `cmd` syntax and does not work from Git Bash.

## Usage

```
rtsched generate [options]   generate a task set, print the report, save the CSV
rtsched analyze --in FILE    load a saved task set and print its report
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
  io/               CSV save/load, report
data/               generated task sets
Makefile
```

## Model assumptions

- One processor core, no migration.
- Preemptive, job-level scheduling (EDF).
- Independent tasks: no shared resources, blocking or precedence constraints, and no OS overhead.
- All times are positive integers in ticks.
- Base set: Dᵢ = Tᵢ and Oᵢ = 0.