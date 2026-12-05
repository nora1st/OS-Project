// RoundRobin.h - Member 3: Round Robin Scheduling
#pragma once

#include "Process.h"

SchedulingResult runRoundRobin(
    std::vector<Process> processes,
    int quantum
);
