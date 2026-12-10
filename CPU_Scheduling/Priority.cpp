
#include "../include/Process.h"
#include <algorithm>

vector<Process> PriorityPreemptive(
    const vector<Process>& processes,
    vector<GanttEntry>& chart
) {
    vector<Process> result = processes;

    chart.clear();

    int n = static_cast<int>(result.size());

    vector<int> remaining(n);

    for (int i = 0; i < n; i++) {
        remaining[i] = result[i].burstTime;
    }

    int currentTime = 0;
    int completed = 0;

    while (completed < n) {

        int selected = -1;

        // Select the available process with highest priority.
        // Smaller priority number means higher priority.
        for (int i = 0; i < n; i++) {

            if (remaining[i] <= 0 ||
                result[i].arrivalTime > currentTime) {
                continue;
            }

            if (selected == -1 ||
                result[i].priority < result[selected].priority ||
                (result[i].priority == result[selected].priority &&
                 (result[i].arrivalTime < result[selected].arrivalTime ||
                  (result[i].arrivalTime == result[selected].arrivalTime &&
                   result[i].pid < result[selected].pid)))) {

                selected = i;
            }
        }

        // If no process is available, move to the next arrival.
        if (selected == -1) {

            int nextArrival = -1;

            for (int i = 0; i < n; i++) {

                if (remaining[i] > 0 &&
                    (nextArrival == -1 ||
                     result[i].arrivalTime < nextArrival)) {

                    nextArrival = result[i].arrivalTime;
                }
            }

            if (nextArrival > currentTime) {
                chart.push_back({
                    -1, currentTime, nextArrival
                });
            }

            currentTime = nextArrival;
            continue;
        }

        Process& p = result[selected];

        int startTime = currentTime;

        remaining[selected]--;
        currentTime++;

        // Update completion and scheduling metrics.
        if (remaining[selected] == 0) {

            p.completionTime = currentTime;

            p.turnaroundTime =
                p.completionTime - p.arrivalTime;

            p.waitingTime =
                p.turnaroundTime - p.burstTime;

            completed++;
        }

        // Merge consecutive execution intervals of the same process.
        if (!chart.empty() &&
            chart.back().pid == p.pid &&
            chart.back().endTime == startTime) {

            chart.back().endTime = currentTime;

        } else {

            chart.push_back({
                p.pid, startTime, currentTime
            });
        }
    }

    // Return processes ordered by PID.
    sort(result.begin(), result.end(),
        [](const Process& a, const Process& b) {
            return a.pid < b.pid;
        });

    return result;
}
