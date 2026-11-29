# CPU Scheduling Simulator (C++)

**Course:** Operating Systems

Simulates three CPU scheduling algorithms on a set of processes and prints a Gantt chart plus waiting and turnaround times:

- First Come First Served (FCFS)
- Shortest Job First (non-preemptive)
- Round Robin (configurable time quantum)

## Build and run
```
g++ -O2 -std=c++17 scheduler.cpp -o scheduler
./scheduler        # Round Robin quantum = 3
./scheduler 4      # Round Robin quantum = 4
```

## Sample result (P1..P4 with burst times 8, 4, 9, 5)
| Algorithm | Avg waiting time | Avg turnaround time |
|-----------|------------------|---------------------|
| FCFS | 8.75 | 15.25 |
| SJF | 7.75 | 14.25 |
| Round Robin (q = 3) | 13.50 | 20.00 |

SJF gives the lowest average waiting time here, while Round Robin shares the CPU more fairly at the cost of more context switches. Edit the process list in `main()` to try your own data.
