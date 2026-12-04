#include "Process.h"
#include <algorithm>

SchedulingResult priorityPreemptive(
    std::vector<Process> processes) {

    SchedulingResult result;
    result.algorithm = "Priority Preemptive";

    int n = processes.size();
    int currentTime = 0;
    int completed = 0;

    std::vector<int> remaining(n);

    for (int i = 0; i < n; i++) {
        remaining[i] = processes[i].burst;
    }

    while (completed < n) {

        int selected = -1;

        // Find the highest priority available process
        for (int i = 0; i < n; i++) {

            if (processes[i].arrival <= currentTime &&
                remaining[i] > 0) {

                if (selected == -1 ||
                    processes[i].priority <
                    processes[selected].priority) {

                    selected = i;
                }
            }
        }

        // If no process is available, CPU stays idle
        if (selected == -1) {

            int nextArrival = -1;

            for (int i = 0; i < n; i++) {

                if (remaining[i] > 0) {

                    if (nextArrival == -1 ||
                        processes[i].arrival < nextArrival) {

                        nextArrival = processes[i].arrival;
                    }
                }
            }

            addGantt(result.gantt, -1,
                     currentTime, nextArrival);

            currentTime = nextArrival;
            continue;
        }

        Process& p = processes[selected];

        // Record the first start time
        if (p.start == -1) {
            p.start = currentTime;
        }

        // Execute for one time unit
        addGantt(result.gantt, p.pid,
                 currentTime, currentTime + 1);

        remaining[selected]--;
        currentTime++;

        // Check if process is completed
        if (remaining[selected] == 0) {

            p.completion = currentTime;
            completed++;
        }
    }

    result.processes = processes;

    std::sort(result.processes.begin(),
              result.processes.end(),
              [](const Process& a, const Process& b) {
                  return a.pid < b.pid;
              });

    computeMetrics(result);

    return result;
}