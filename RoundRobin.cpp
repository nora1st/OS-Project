// RoundRobin.cpp - Member 3: Round Robin Scheduling
#include "RoundRobin.h"

#include <algorithm>
#include <deque>
#include <stdexcept>

// ---------- Round Robin ----------
SchedulingResult runRoundRobin(
    std::vector<Process> processes,
    int quantum) {

    if (quantum <= 0) {
        throw std::invalid_argument(
            "Time Quantum must be greater than zero."
        );
    }

    SchedulingResult result;
    result.algorithm = "Round Robin";

    const int n = static_cast<int>(processes.size());

    if (n == 0) {
        return result;
    }

    // Sort by arrival time, then by PID.
    std::sort(
        processes.begin(),
        processes.end(),
        [](const Process& a, const Process& b) {
            if (a.arrival != b.arrival)
                return a.arrival < b.arrival;
            return a.pid < b.pid;
        }
    );

    // Track remaining burst time for each process.
    std::vector<int> remaining(n);

    for (int i = 0; i < n; ++i) {
        if (processes[i].burst <= 0 || processes[i].arrival < 0) {
            throw std::invalid_argument(
                "Arrival time must be non-negative and burst time must be positive."
            );
        }

        remaining[i] = processes[i].burst;
        processes[i].start = -1;
        processes[i].completion = 0;
    }

    std::deque<int> readyQueue;

    int currentTime = 0;
    int completed = 0;
    int nextProcess = 0;

    while (completed < n) {

        // If no process is ready, advance to the next arrival.
        if (readyQueue.empty() &&
            nextProcess < n &&
            currentTime < processes[nextProcess].arrival) {

            addGantt(
                result.gantt,
                -1,
                currentTime,
                processes[nextProcess].arrival
            );

            currentTime = processes[nextProcess].arrival;
        }

        // Add all processes that have arrived.
        while (nextProcess < n &&
               processes[nextProcess].arrival <= currentTime) {
            readyQueue.push_back(nextProcess);
            ++nextProcess;
        }

        int index = readyQueue.front();
        readyQueue.pop_front();

        Process& p = processes[index];

        // Record the first time this process gets the CPU.
        if (p.start == -1) {
            p.start = currentTime;
        }

        // Run for one quantum or until the process finishes.
        const int executionTime = std::min(quantum, remaining[index]);

        addGantt(
            result.gantt,
            p.pid,
            currentTime,
            currentTime + executionTime
        );

        currentTime += executionTime;
        remaining[index] -= executionTime;

        // Add newly arrived processes before re-queuing this process.
        while (nextProcess < n &&
               processes[nextProcess].arrival <= currentTime) {
            readyQueue.push_back(nextProcess);
            ++nextProcess;
        }

        if (remaining[index] == 0) {
            p.completion = currentTime;
            ++completed;
        } else {
            // The process did not finish; move it to the back.
            readyQueue.push_back(index);
        }
    }

    // Store results in PID order, matching the team's other algorithms.
    result.processes = processes;

    std::sort(
        result.processes.begin(),
        result.processes.end(),
        [](const Process& a, const Process& b) {
            return a.pid < b.pid;
        }
    );

    // Use the shared metrics function from Process.h.
    computeMetrics(result);

    return result;
}
