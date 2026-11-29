// CPU Scheduling Simulator (Operating Systems)
// Algorithms: FCFS, SJF (non-preemptive), Round Robin.
// Build: g++ -O2 -std=c++17 scheduler.cpp -o scheduler
// Run:   ./scheduler            (uses a built-in sample)
//        ./scheduler 4          (Round Robin time quantum = 4)
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <queue>
#include <string>
#include <vector>

struct Process {
    std::string name;
    int arrival;
    int burst;
    int remaining;
    int completion = 0;
    int waiting = 0;
    int turnaround = 0;
};

struct Slice { std::string name; int start; int end; };

static void report(const std::string& title, std::vector<Process> procs, const std::vector<Slice>& gantt) {
    std::cout << "\n=== " << title << " ===\nGantt chart: ";
    for (const auto& s : gantt) std::cout << "| " << s.name << " (" << s.start << "-" << s.end << ") ";
    std::cout << "|\n";
    std::cout << std::left << std::setw(6) << "PID" << std::setw(9) << "Arrival" << std::setw(7) << "Burst"
              << std::setw(12) << "Completion" << std::setw(12) << "Turnaround" << "Waiting\n";
    double totalW = 0, totalT = 0;
    for (auto& p : procs) {
        p.turnaround = p.completion - p.arrival;
        p.waiting = p.turnaround - p.burst;
        totalW += p.waiting;
        totalT += p.turnaround;
        std::cout << std::setw(6) << p.name << std::setw(9) << p.arrival << std::setw(7) << p.burst
                  << std::setw(12) << p.completion << std::setw(12) << p.turnaround << p.waiting << "\n";
    }
    std::cout << std::fixed << std::setprecision(2) << "Average waiting time    : " << totalW / procs.size() << "\n"
              << "Average turnaround time : " << totalT / procs.size() << "\n";
}

static void addSlice(std::vector<Slice>& g, const std::string& name, int start, int end) {
    if (!g.empty() && g.back().name == name && g.back().end == start) g.back().end = end;  // merge neighbours
    else g.push_back({name, start, end});
}

static void fcfs(std::vector<Process> procs) {
    std::sort(procs.begin(), procs.end(), [](auto& a, auto& b) { return a.arrival < b.arrival; });
    std::vector<Slice> gantt;
    int time = 0;
    for (auto& p : procs) {
        time = std::max(time, p.arrival);
        addSlice(gantt, p.name, time, time + p.burst);
        time += p.burst;
        p.completion = time;
    }
    report("First Come First Served (FCFS)", procs, gantt);
}

static void sjf(std::vector<Process> procs) {
    std::vector<Slice> gantt;
    int time = 0, done = 0, n = procs.size();
    std::vector<bool> finished(n, false);
    while (done < n) {
        int pick = -1;
        for (int i = 0; i < n; ++i)
            if (!finished[i] && procs[i].arrival <= time && (pick == -1 || procs[i].burst < procs[pick].burst)) pick = i;
        if (pick == -1) { ++time; continue; }  // CPU idle
        addSlice(gantt, procs[pick].name, time, time + procs[pick].burst);
        time += procs[pick].burst;
        procs[pick].completion = time;
        finished[pick] = true;
        ++done;
    }
    report("Shortest Job First (non-preemptive)", procs, gantt);
}

static void roundRobin(std::vector<Process> procs, int quantum) {
    std::sort(procs.begin(), procs.end(), [](auto& a, auto& b) { return a.arrival < b.arrival; });
    std::vector<Slice> gantt;
    std::queue<int> ready;
    int n = procs.size(), time = 0, next = 0, done = 0;
    while (done < n) {
        while (next < n && procs[next].arrival <= time) ready.push(next++);
        if (ready.empty()) { time = procs[next].arrival; continue; }
        int i = ready.front(); ready.pop();
        int run = std::min(quantum, procs[i].remaining);
        addSlice(gantt, procs[i].name, time, time + run);
        time += run;
        procs[i].remaining -= run;
        while (next < n && procs[next].arrival <= time) ready.push(next++);  // new arrivals go first
        if (procs[i].remaining > 0) ready.push(i);
        else { procs[i].completion = time; ++done; }
    }
    report("Round Robin (quantum = " + std::to_string(quantum) + ")", procs, gantt);
}

int main(int argc, char** argv) {
    int quantum = argc > 1 ? std::atoi(argv[1]) : 3;
    if (quantum <= 0) { std::cerr << "Quantum must be positive\n"; return 1; }
    std::vector<Process> procs = {
        {"P1", 0, 8, 8}, {"P2", 1, 4, 4}, {"P3", 2, 9, 9}, {"P4", 3, 5, 5},
    };
    fcfs(procs);
    sjf(procs);
    roundRobin(procs, quantum);
    return 0;
}
