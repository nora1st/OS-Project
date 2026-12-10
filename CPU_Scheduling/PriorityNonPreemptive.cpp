
#include "../include/Process.h"
#include <algorithm>

vector<Process> PriorityNonPreemptive(
    const vector<Process>& processes,
    vector<GanttEntry>& chart
) {
    vector<Process> result = processes;

    chart.clear();

    int n = static_cast<int>(result.size());
    vector<bool> completed(n, false);

    int currentTime = 0;
    int finished = 0;

    while (finished < n) {

        int selected = -1;

        // Select the available process with highest priority.
        // Smaller number means higher priority.
        for (int i = 0; i < n; i++) {

            if (completed[i] ||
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

        // CPU idle: move to the next arrival.
        if (selected == -1) {

            int nextArrival = -1;

            for (int i = 0; i < n; i++) {

                if (!completed[i] &&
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

        currentTime += p.burstTime;

        p.completionTime = currentTime;

        p.turnaroundTime =
            p.completionTime - p.arrivalTime;

        p.waitingTime =
            p.turnaroundTime - p.burstTime;

        chart.push_back({
            p.pid, startTime, currentTime
        });

        completed[selected] = true;
        finished++;
    }

    // Sort processes by PID.
    sort(result.begin(), result.end(),
        [](const Process& a, const Process& b) {
            return a.pid < b.pid;
        });

    return result;
}
