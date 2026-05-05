# Process Scheduling Debugger

A terminal-based visualizer for classic CPU process scheduling algorithms, written in C. Randomly generates a set of processes and steps through the selected algorithm in real time, printing color-coded state tables at each scheduling event.

---

## Algorithms Supported

**Preemptive**
- Round Robin (RR) — configurable time quantum
- Shortest Remaining Time First (SRTF)
- Priority Scheduling (higher number = higher priority)

**Non-Preemptive**
- First Come First Served (FCFS)
- Shortest Job First (SJF)

---

## How It Works

On launch the program randomly assigns each process a burst time, arrival time, and priority. It then walks through the chosen algorithm and prints a state table every time a scheduling decision is made, showing each process as `READY`, `RUNNING`, or `TERMINATED`.

Round Robin pauses at each step and waits for you to press Enter, so you can follow the execution at your own pace.

---

## Building & Running

**GCC / Clang (Linux, macOS)**
```bash
gcc -o scheduler process_scheduler.c
./scheduler
```

**Visual Studio**
Open the `.c` file in a new empty C project and build normally. The `_CRT_SECURE_NO_WARNINGS` define at the top suppresses MSVC security warnings automatically.

**Dev-C++**
Add the file to a new project and hit Compile & Run.

---

## Usage

```
Enter the number of processes (1-10): 4

Choose Scheduling Type:
1. Preemptive
2. Non-Preemptive

# If Preemptive:
Choose Preemptive Scheduling Algorithm:
1. Round Robin
2. Shortest Remaining Time First (SRTF)
3. Priority Scheduling

# If Round Robin:
Enter the time quantum: 3
```

The program then prints a live state table at each scheduling event until all processes terminate.

---

## Requirements

- C99 or later
- A terminal that supports ANSI escape codes (color output). On Windows, use Windows Terminal or enable virtual terminal processing — the classic `cmd.exe` may not render colors correctly.

---

## Notes

- Supports up to 10 processes per run.
- SRTF and Priority Scheduling print a new table only when the running process changes, not on every clock tick, to keep output readable.
- Process burst times are fixed (10–55 units); arrival times and priorities are randomized each run.
