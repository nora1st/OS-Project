#include <iostream>
#include <vector>
#include <iomanip>
#include <limits>
#include <string>

#include "include/Process.h"
#include "Bankers/Bankers.h"

using namespace std;

// Read an integer with a minimum allowed value.
bool readInteger(const string& message, int& value, int minimum) {

    while (true) {

        cout << message;

        if (cin >> value) {

            if (value >= minimum)
                return true;

            cout << "Invalid input. Minimum value is "
                 << minimum << ".\n";

        } else {

            if (cin.eof())
                return false;

            cout << "Invalid input. Enter an integer.\n";

            cin.clear();
            cin.ignore(
                numeric_limits<streamsize>::max(), '\n'
            );
        }
    }
}

// Read process information.
bool readProcesses(vector<Process>& processes) {

    int n;

    if (!readInteger(
        "Enter number of processes: ", n, 1
    )) {
        return false;
    }

    processes.clear();

    for (int i = 0; i < n; i++) {

        Process p{};

        p.pid = i + 1;

        cout << "\nProcess P" << p.pid << "\n";

        if (!readInteger(
            "Arrival Time: ", p.arrivalTime, 0
        )) {
            return false;
        }

        if (!readInteger(
            "Burst Time: ", p.burstTime, 1
        )) {
            return false;
        }

        if (!readInteger(
            "Priority (smaller number = higher priority): ",
            p.priority, 0
        )) {
            return false;
        }

        processes.push_back(p);
    }

    return true;
}

// Display scheduling results.
void displayResults(
    const vector<Process>& processes,
    const vector<GanttEntry>& chart
) {

    double totalWT = 0;
    double totalTAT = 0;

    cout << "\n========== Scheduling Results ==========\n";

    cout << left
         << setw(10) << "PID"
         << setw(18) << "Waiting Time"
         << setw(20) << "Turnaround Time"
         << setw(18) << "Completion Time"
         << "\n";

    for (const auto& p : processes) {

        cout << left
             << setw(10) << p.pid
             << setw(18) << p.waitingTime
             << setw(20) << p.turnaroundTime
             << setw(18) << p.completionTime
             << "\n";

        totalWT += p.waitingTime;
        totalTAT += p.turnaroundTime;
    }

    cout << fixed << setprecision(2);

    cout << "\nAverage Waiting Time: "
         << totalWT / processes.size() << "\n";

    cout << "Average Turnaround Time: "
         << totalTAT / processes.size() << "\n";

    cout << "\n========== Gantt Chart ==========\n";

    for (const auto& entry : chart) {

        if (entry.pid == -1)
            cout << "IDLE";
        else
            cout << "P" << entry.pid;

        cout << " [" << entry.startTime
             << " - " << entry.endTime << "]\n";
    }

    cout << "========================================\n";
}

// Main menu.
void displayMenu() {

    cout << "\n====================================\n";
    cout << "     OPERATING SYSTEMS PROJECT\n";
    cout << "====================================\n";

    cout << "1. FCFS Scheduling\n";
    cout << "2. SJF Scheduling\n";
    cout << "3. Priority Preemptive Scheduling\n";
    cout << "4. Priority Non-Preemptive Scheduling\n";
    cout << "5. Round Robin Scheduling\n";
    cout << "6. Banker's Algorithm\n";
    cout << "0. Exit\n";

    cout << "====================================\n";
}

int main() {

    int choice;

    while (true) {

        displayMenu();

        if (!readInteger("Enter your choice: ", choice, 0))
            break;

        if (choice == 0) {

            cout << "\nExiting program. Goodbye!\n";
            break;
        }

        if (choice == 6) {

            cout << "\n========== Banker's Algorithm ==========\n";

            BankersAlgorithm();

            // Recover from invalid input inside Banker's Algorithm.
            if (!cin) {

                if (cin.eof())
                    break;

                cin.clear();
                cin.ignore(
                    numeric_limits<streamsize>::max(), '\n'
                );
            }

            continue;
        }

        if (choice < 1 || choice > 6) {

            cout << "\nInvalid choice. Please select 0-6.\n";
            continue;
        }

        vector<Process> processes;

        if (!readProcesses(processes))
            break;

        vector<GanttEntry> chart;
        vector<Process> result;

        try {

            switch (choice) {

                case 1:
                    cout << "\nRunning FCFS...\n";
                    result = FCFS(processes, chart);
                    break;

                case 2:
                    cout << "\nRunning SJF...\n";
                    result = SJF(processes, chart);
                    break;

                case 3:
                    cout << "\nRunning Priority Preemptive...\n";
                    result = PriorityPreemptive(processes, chart);
                    break;

                case 4:
                    cout << "\nRunning Priority Non-Preemptive...\n";
                    result = PriorityNonPreemptive(processes, chart);
                    break;

                case 5: {

                    int quantum;

                    if (!readInteger(
                        "Enter Time Quantum: ", quantum, 1
                    )) {
                        return 0;
                    }

                    cout << "\nRunning Round Robin...\n";

                    result = RoundRobin(
                        processes, quantum, chart
                    );

                    break;
                }
            }

            displayResults(result, chart);

        } catch (const exception& e) {

            cout << "\nError: " << e.what() << "\n";
        }
    }

    return 0;
}
