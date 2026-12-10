OS Project: CPU Scheduling and Banker's Algorithm

Project Description

This project simulates CPU Scheduling Algorithms and the Banker's Algorithm using C++.

Implemented Algorithms

CPU Scheduling

First Come First Served (FCFS)

Shortest Job First (SJF)

Priority Preemptive

Priority Non-Preemptive

Round Robin

Deadlock Avoidance

Banker's Algorithm

Safety Check

Safe Sequence Detection

Features

Calculates Waiting Time and Turnaround Time.

Displays process execution order.

Shows Gantt Charts.

Calculates average scheduling times.

Determines whether the system is in a SAFE or UNSAFE state.

Requirements

C++ Compiler (G++ recommended)

C++17 or later

How to Compile

g++ -std=c++17 -Wall -Wextra -pedantic main.cpp CPU_Scheduling/FCFS.cpp CPU_Scheduling/SJF.cpp CPU_Scheduling/Priority.cpp CPU_Scheduling/PriorityNonPreemptive.cpp CPU_Scheduling/RoundRobin.cpp Bankers/Bankers.cpp -o OS_Project

How to Run

./OS_Project

Project Structure

CPU_Scheduling/: CPU Scheduling implementations.

Bankers/: Banker's Algorithm implementation.

include/: Shared header files.

main.cpp: Main program.

Language

C++
