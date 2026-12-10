
#include "../include/Process.h"
#include <algorithm>
#include <deque>
#include <stdexcept>

vector<Process> RoundRobin(
    const vector<Process>& processes,
    int quantum,
    vector<GanttEntry>& chart
) {
    if (quantum <= 0) {
        throw invalid_argument(
            "Time Quantum must be greater than zero."
        );
    }

    vector<Process> result = processes;
    chart.clear();

    int n = static_cast<int>(result.size());

    if (n == 0) {
        return result;
    }

    // Sort processes by arrival time, then PID.
    sort(result.begin(), result.end(),
        [](const Process& a, const Process& b) {
            if (a.arrivalTime != b.arrivalTime)
                return a.arrivalTime < b.arrivalTime;

            return a.pid < b.pid;
        });

    vector<int> remaining(n);

    for (int i = 0; i < n; i++) {

        if (result[i].burstTime <= 0 ||
            result[i].arrivalTime < 0) {
            throw invalid_argument(
                "Arrival time must be non-negative "
                "and burst time must be positive."
            );
        }

        remaining[i] = result[i].burstTime;
    }

    deque<int> readyQueue;

    int currentTime = 0;
    int completed = 0;
    int nextProcess = 0;

    while (completed < n) {

        // Move time forward if the ready queue is empty.
        if (readyQueue.empty() &&
            nextProcess < n &&
            currentTime < result[nextProcess].arrivalTime) {

            chart.push_back({
                -1,
                currentTime,
                result[nextProcess].arrivalTime
            });

            currentTime = result[nextProcess].arrivalTime;
        }

        // Add arrived processes to the ready queue.
        while (nextProcess < n &&
               result[nextProcess].arrivalTime <= currentTime) {

            readyQueue.push_back(nextProcess);
            nextProcess++;
        }

        int index = readyQueue.front();
        readyQueue.pop_front();

        Process& p = result[index];

        int executionTime =
            min(quantum, remaining[index]);

        int startTime = currentTime;

        currentTime += executionTime;
        remaining[index] -= executionTime;

        // Record the execution interval.
        if (!chart.empty() &&
            chart.back().pid == p.pid &&
            chart.back().endTime == startTime) {

            chart.back().endTime = currentTime;

        } else {

            chart.push_back({
                p.pid,
                startTime,
                currentTime
            });
        }

        // Add newly arrived processes.
        while (nextProcess < n &&
               result[nextProcess].arrivalTime <= currentTime) {

            readyQueue.push_back(nextProcess);
            nextProcess++;
        }

        if (remaining[index] == 0) {

            p.completionTime = currentTime;

            p.turnaroundTime =
                p.completionTime - p.arrivalTime;

            p.waitingTime =
                p.turnaroundTime - p.burstTime;

            completed++;

        } else {

            readyQueue.push_back(index);
        }
    }

    // Return processes sorted by PID.
    sort(result.begin(), result.end(),
        [](const Process& a, const Process& b) {
            return a.pid < b.pid;
        });

    return result;
}
