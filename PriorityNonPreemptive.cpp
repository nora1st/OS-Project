
#include "Process.h"
#include <algorithm>

SchedulingResult priorityNonPreemptive(
    std::vector<Process> processes) {

    SchedulingResult result;
    result.algorithm = "Priority Non-Preemptive";

    int n = processes.size();
    int currentTime = 0;
    int completed = 0;

    std::vector<bool> done(n, false);

    while (completed < n) {

        int selected = -1;

        for (int i = 0; i < n; i++) {

            if (!done[i] &&
                processes[i].arrival <= currentTime) {

                if (selected == -1 ||
                    processes[i].priority <
                    processes[selected].priority) {

                    selected = i;
                }
            }
        }

        if (selected == -1) {
            int nextArrival = -1;

            for (int i = 0; i < n; i++) {
                if (!done[i]) {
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

        if (p.start == -1)
            p.start = currentTime;

        currentTime += p.burst;
        p.completion = currentTime;

        addGantt(result.gantt, p.pid,
                 p.start, p.completion);

        done[selected] = true;
        completed++;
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
