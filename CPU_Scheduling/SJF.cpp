
#include "../include/Process.h"
#include <algorithm>
#include <vector>

vector<Process> SJF(
    const vector<Process>& processes,
    vector<GanttEntry>& chart
) {
    vector<Process> result = processes;
    chart.clear();

    int n = static_cast<int>(result.size());

    vector<bool> completed(n, false);

    int finished = 0;
    int currentTime = 0;

    while (finished < n) {

        int best = -1;

        // Find the shortest available process
        for (int i = 0; i < n; i++) {

            if (completed[i] ||
                result[i].arrivalTime > currentTime)
                continue;

            if (best == -1 ||
                result[i].burstTime < result[best].burstTime ||
                (result[i].burstTime == result[best].burstTime &&
                 (result[i].arrivalTime < result[best].arrivalTime ||
                  (result[i].arrivalTime == result[best].arrivalTime &&
                   result[i].pid < result[best].pid)))) {

                best = i;
            }
        }

        // No process is available
        if (best == -1) {

            int nextArrival = -1;

            for (int i = 0; i < n; i++) {

                if (!completed[i] &&
                    (nextArrival == -1 ||
                     result[i].arrivalTime < nextArrival)) {

                    nextArrival = result[i].arrivalTime;
                }
            }

            chart.push_back({
                -1,
                currentTime,
                nextArrival
            });

            currentTime = nextArrival;
            continue;
        }

        Process& p = result[best];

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

        completed[best] = true;
        finished++;
    }

    // Return processes sorted by PID
    sort(result.begin(), result.end(),
        [](const Process& a, const Process& b) {
            return a.pid < b.pid;
        });

    return result;
}
