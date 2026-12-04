// Banker's Algorithm - Deadlock Avoidance
// by raghad alharthi
// Checks if the system is in a safe state and prints the safe sequence

#include <iostream>
#include <vector>
#include <string>
using namespace std;

// قراءة ارقام (رقم رقم او لصق مصفوفة) ونوقف لما يجي end
vector<int> readNumbers() {
    vector<int> nums;
    int x;
    while (cin >> x)
        nums.push_back(x);

    cin.clear();        // القراءة وقفت عند end فنرجعها تشتغل
    string word;
    cin >> word;        // نشيل كلمة end من الادخال
    return nums;
}

int main() {
    int n = 0, m = 0;

    // نكرر السؤال لين المستخدم يدخل رقم صحيح
    cout << "Number of processes: ";
    while (!(cin >> n) || n <= 0) {
        if (cin.eof()) return 1;
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid. Enter a positive number: ";
    }
    cout << "Number of resource types: ";
    while (!(cin >> m) || m <= 0) {
        if (cin.eof()) return 1;
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid. Enter a positive number: ";
    }

    cout << "Enter Allocation matrix (type end when finished):\n";
    vector<int> a = readNumbers();

    cout << "Enter Max matrix (type end when finished):\n";
    vector<int> b = readNumbers();

    cout << "Enter Available vector (type end when finished):\n";
    vector<int> avail = readNumbers();

    // التأكد ان عدد الارقام يطابق العمليات والموارد
    if ((int)a.size() != n * m || (int)b.size() != n * m || (int)avail.size() != m) {
        cout << "Error: the amount of numbers does not match the input sizes.\n";
        return 1;
    }

    // ترتيب الارقام في مصفوفات
    vector<vector<int>> alloc(n, vector<int>(m));
    vector<vector<int>> mx(n, vector<int>(m));
    vector<vector<int>> need(n, vector<int>(m));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            alloc[i][j] = a[i * m + j];
            mx[i][j] = b[i * m + j];
        }
    }

    // الاقصى لازم يكون اكبر من او يساوي المخصص
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (alloc[i][j] > mx[i][j]) {
                cout << "Error: Allocation is bigger than Max for P" << i << ".\n";
                return 1;
            }
        }
    }

    // حساب المطلوب = الاقصى - المخصص
    cout << "\nNeed matrix:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            need[i][j] = mx[i][j] - alloc[i][j];
            cout << need[i][j] << " ";
        }
        cout << endl;
    }

    // فحص الامان
    vector<int> work = avail;
    vector<bool> finish(n, false);
    vector<int> seq;

    bool found = true;
    while (found) {
        found = false;
        for (int i = 0; i < n; i++) {
            if (finish[i]) continue;

            // هل المطلوب اقل من او يساوي المتاح الحالي
            bool ok = true;
            for (int j = 0; j < m; j++)
                if (need[i][j] > work[j])
                    ok = false;

            if (ok) {
                // العملية تخلص وترجع مواردها للمتاح
                for (int j = 0; j < m; j++)
                    work[j] += alloc[i][j];
                finish[i] = true;
                seq.push_back(i);
                found = true;
            }
        }
    }

    // اذا كل العمليات خلصت فالنظام آمن
    bool safe = true;
    for (int i = 0; i < n; i++)
        if (!finish[i])
            safe = false;

    if (safe) {
        cout << "\nThe system is in a SAFE state.\n";
        cout << "Safe sequence: ";
        for (int i = 0; i < n; i++)
            cout << "P" << seq[i] << " ";
        cout << endl;
    } else {
        cout << "\nThe system is in an UNSAFE state.\n";
    }

    return 0;
}
