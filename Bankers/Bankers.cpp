
#include <iostream>
#include <vector>
#include <limits>

using namespace std;

// Read a positive integer.
int readPositiveInt(const string& message) {
    int value;

    while (true) {
        cout << message;

        if (cin >> value && value > 0)
            return value;

        cout << "Invalid input. Enter a positive integer.\n";

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Banker's Algorithm
void BankersAlgorithm() {

    int n = readPositiveInt("Number of processes: ");
    int m = readPositiveInt("Number of resource types: ");

    vector<vector<int>> allocation(n, vector<int>(m));
    vector<vector<int>> maxNeed(n, vector<int>(m));
    vector<vector<int>> need(n, vector<int>(m));

    vector<int> available(m);

    cout << "\nEnter Allocation Matrix:\n";

    for (int i = 0; i < n; i++) {
        cout << "P" << i << ": ";

        for (int j = 0; j < m; j++) {
            cin >> allocation[i][j];

            if (!cin || allocation[i][j] < 0) {
                cout << "Invalid Allocation value.\n";
                return;
            }
        }
    }

    cout << "\nEnter Max Matrix:\n";

    for (int i = 0; i < n; i++) {
        cout << "P" << i << ": ";

        for (int j = 0; j < m; j++) {
            cin >> maxNeed[i][j];

            if (!cin || maxNeed[i][j] < allocation[i][j]) {
                cout << "Invalid Max value. Max must be >= Allocation.\n";
                return;
            }

            need[i][j] = maxNeed[i][j] - allocation[i][j];
        }
    }

    cout << "\nEnter Available Vector:\n";

    for (int j = 0; j < m; j++) {
        cin >> available[j];

        if (!cin || available[j] < 0) {
            cout << "Invalid Available value.\n";
            return;
        }
    }

    // Display Need Matrix
    cout << "\nNeed Matrix:\n";

    for (int i = 0; i < n; i++) {
        cout << "P" << i << ": ";

        for (int j = 0; j < m; j++) {
            cout << need[i][j] << " ";
        }

        cout << "\n";
    }

    // Safety Algorithm
    vector<int> work = available;
    vector<bool> finish(n, false);
    vector<int> safeSequence;

    bool found;

    do {
        found = false;

        for (int i = 0; i < n; i++) {

            if (finish[i])
                continue;

            bool canFinish = true;

            for (int j = 0; j < m; j++) {
                if (need[i][j] > work[j]) {
                    canFinish = false;
                    break;
                }
            }

            if (canFinish) {

                for (int j = 0; j < m; j++) {
                    work[j] += allocation[i][j];
                }

                finish[i] = true;
                safeSequence.push_back(i);
                found = true;
            }
        }

    } while (found);

    // Check system state
    bool safe = true;

    for (int i = 0; i < n; i++) {
        if (!finish[i]) {
            safe = false;
            break;
        }
    }

    if (safe) {

        cout << "\nThe system is in a SAFE state.\n";

        cout << "Safe Sequence: ";

        for (size_t i = 0; i < safeSequence.size(); i++) {
            cout << "P" << safeSequence[i];

            if (i != safeSequence.size() - 1)
                cout << " -> ";
        }

        cout << "\n";

    } else {

        cout << "\nThe system is in an UNSAFE state.\n";
        cout << "No safe sequence exists.\n";
    }
}
