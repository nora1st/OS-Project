// Process.h - shared header for the whole team (C++17)
#pragma once
#include <vector>
#include <string>
#include <iostream>
#include <iomanip>

struct Process {
    int pid = 0;
    int arrival = 0;
    int burst = 0;
    int priority = 0;      // lower number = higher priority (team convention)
    // Filled by the scheduling algorithms:
    int start = -1;        // first time the process gets the CPU
    int completion = 0;
    int waiting = 0;       // turnaround - burst
    int turnaround = 0;    // completion - arrival
};

// One block in the Gantt chart. pid = -1 means CPU idle.
struct GanttEntry {
    int pid;
    int start;
    int end;
};

struct SchedulingResult {
    std::string algorithm;
    std::vector<Process> processes;   // sorted by pid
    std::vector<GanttEntry> gantt;
    double avgWaiting = 0.0;
    double avgTurnaround = 0.0;
};

// Computes waiting/turnaround for each process and the averages.
inline void computeMetrics(SchedulingResult& r) {
    double sw = 0, st = 0;
    for (auto& p : r.processes) {
        p.turnaround = p.completion - p.arrival;
        p.waiting = p.turnaround - p.burst;
        sw += p.waiting;
        st += p.turnaround;
    }
    int n = static_cast<int>(r.processes.size());
    r.avgWaiting = n ? sw / n : 0.0;
    r.avgTurnaround = n ? st / n : 0.0;
}

// Appends a Gantt block, merging with the previous one if same pid.
inline void addGantt(std::vector<GanttEntry>& g, int pid, int s, int e) {
    if (s >= e) return;
    if (!g.empty() && g.back().pid == pid && g.back().end == s) g.back().end = e;
    else g.push_back({pid, s, e});
}

// Prints the results table, text Gantt chart and averages.
inline void printResult(const SchedulingResult& r) {
    std::cout << "\n===== " << r.algorithm << " =====\n";
    std::cout << std::left << std::setw(6) << "PID" << std::setw(9) << "Arrival"
              << std::setw(7) << "Burst" << std::setw(10) << "Priority"
              << std::setw(12) << "Completion" << std::setw(12) << "Turnaround"
              << std::setw(8) << "Waiting" << "\n";
    std::cout << std::string(64, '-') << "\n";
    for (const auto& p : r.processes) {
        std::cout << std::left << "P" << std::setw(5) << p.pid << std::setw(9) << p.arrival
                  << std::setw(7) << p.burst << std::setw(10) << p.priority
                  << std::setw(12) << p.completion << std::setw(12) << p.turnaround
                  << std::setw(8) << p.waiting << "\n";
    }
    std::cout << "\nGantt Chart:\n";
    std::string top = "|", bottom;
    for (const auto& g : r.gantt) {
        std::string label = (g.pid < 0) ? "Idle" : "P" + std::to_string(g.pid);
        int width = std::max<int>(static_cast<int>(label.size()) + 2, 6);
        int lp = (width - static_cast<int>(label.size())) / 2;
        top += std::string(lp, ' ') + label + std::string(width - lp - label.size(), ' ') + "|";
        std::string t = std::to_string(g.start);
        bottom += t + std::string(std::max<int>(1, width + 1 - static_cast<int>(t.size())), ' ');
    }
    if (!r.gantt.empty()) bottom += std::to_string(r.gantt.back().end);
    std::cout << top << "\n" << bottom << "\n";
    std::cout << std::fixed << std::setprecision(2)
              << "\nAverage Waiting Time    = " << r.avgWaiting
              << "\nAverage Turnaround Time = " << r.avgTurnaround << "\n";
}
