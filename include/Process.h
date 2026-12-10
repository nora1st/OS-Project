
#ifndef PROCESS_H
#define PROCESS_H

#include <vector>

using namespace std;

struct Process {
    int pid;
    int arrivalTime;
    int burstTime;
    int priority;

    int waitingTime = 0;
    int turnaroundTime = 0;
    int completionTime = 0;
    int remainingTime = 0;
};

struct GanttEntry {
    int pid;
    int startTime;
    int endTime;
};

// CPU Scheduling Functions

vector<Process> FCFS(
    const vector<Process>& processes,
    vector<GanttEntry>& chart
);

vector<Process> SJF(
    const vector<Process>& processes,
    vector<GanttEntry>& chart
);

vector<Process> PriorityPreemptive(
    const vector<Process>& processes,
    vector<GanttEntry>& chart
);

vector<Process> PriorityNonPreemptive(
    const vector<Process>& processes,
    vector<GanttEntry>& chart
);

vector<Process> RoundRobin(
    const vector<Process>& processes,
    int quantum,
    vector<GanttEntry>& chart
);

#endif



