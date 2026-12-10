
#include "../include/Process.h"
#include <algorithm>

vector<Process> FCFS(
    const vector<Process>& processes,
    vector<GanttEntry>& chart
) {
    vector<Process> result = processes;
    chart.clear();

    sort(result.begin(), result.end(),
        [](const Process& a, const Process& b) {
            if (a.arrivalTime != b.arrivalTime)
                return a.arrivalTime < b.arrivalTime;

            return a.pid < b.pid;
        });

    int currentTime = 0;

    for (auto& p : result) {

        // CPU idle time
        if (currentTime < p.arrivalTime) {
            chart.push_back({
                -1,
                currentTime,
                p.arrivalTime
            });

            currentTime = p.arrivalTime;
        }

        int startTime = currentTime;

        currentTime += p.burstTime;

        p.completionTime = currentTime;
        p.turnaroundTime = p.completionTime - p.arrivalTime;
        p.waitingTime = p.turnaroundTime - p.burstTime;

        chart.push_back({
            p.pid,
            startTime,
            currentTime
        });
    }

    // Return processes sorted by PID
    sort(result.begin(), result.end(),
        [](const Process& a, const Process& b) {
            return a.pid < b.pid;
        });

    return result;
}
