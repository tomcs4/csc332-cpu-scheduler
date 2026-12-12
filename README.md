# CSC332 CPU Scheduling Simulator

An event-driven CPU scheduling simulator written in C++. It runs three algorithms on the same set of processes and reports total time, average waiting time, CPU efficiency, and each process's service and turnaround times. Every context switch costs 2 time units

## Algorithms

| Algorithm | Type | Author |
|---|---|---|
| Shortest Job First (SJF) | Non-preemptive | Ari |
| Shortest Remaining Time Next (SRTN) | Preemptive | Thomas |
| First Come First Served (FCFS) | Non-preemptive | Arsenii |

## How it works

One shared engine (`simulator.cpp`) keeps a queue of future events sorted by time, jumps the clock from event to event, and handles arrivals, context switches, timer interrupts and completions. Each algorithm file only supplies a rule for choosing the next process and a flag for whether it can preempt

## Files

| File | Purpose |
|---|---|
| `main.cpp` | Reads `input.txt`, runs the three algorithms, prints results and writes `output.txt` |
| `simulator.h`, `simulator.cpp` | Shared engine, data structures and statistics |
| `sjf.cpp`, `srtn.cpp`, `fcfs.cpp` | One algorithm per file |
| `input.txt` | The 50-process input |
| `output.txt` | Output from running the program |
| `graphs/make_graphs.py` | Makes charts from `output.txt` |
| `design_philosophy.txt` | Notes on how and why the code was restructured |

## Input format

```
number_of_processes
process_number arrival_time cpu_time
process_number arrival_time cpu_time
...
```
All values are integers

## Build and run

**Linux, Mac or MinGW:**
```
g++ -std=c++11 main.cpp simulator.cpp sjf.cpp srtn.cpp fcfs.cpp -o cpusim
./cpusim input.txt
```

**Visual Studio:** create a Console App project, add all the `.cpp` files and `simulator.h`, put `input.txt` in the project folder, then press Ctrl+F5.

Results print to the screen and are saved to `output.txt`.

## Charts

After running the program:
```
pip install matplotlib
python graphs/make_graphs.py
```
Run it from the top folder, where `output.txt` is.

## Results (50 processes)

| Algorithm | Total time | Avg waiting time | CPU efficiency |
|---|---|---|---|
| SJF | 2419 | 703.64 | 95.95% |
| SRTN | 2425 | 708.48 | 95.71% |
| FCFS | 2419 | 1176.06 | 95.95% |

## Team

| Member | Algorithm | Role |
|---|---|---|
| Thomas | SRTN | Manager |
| Ari | SJF | [Data Analyst / Business Analyst] |
| Arsenii | FCFS | [Data Analyst / Business Analyst] |

## AI assistance

Claude, an AI assistant from Anthropic, ran tests that helped verify the output, helped draft the presentation slides and speaker notes, and drafted the README.md
