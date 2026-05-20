#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

struct Process {
    int pid, at, bt, ct, tat, wt;
};

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    // Using vector for better compatibility
    vector<Process> p(n);

    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        cout << "Enter Arrival Time and Burst Time for P" << i + 1 << ": ";
        cin >> p[i].at >> p[i].bt;
    }

    // Sort by arrival time
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (p[i].at > p[j].at) {
                swap(p[i], p[j]);
            }
        }
    }

    int time = 0;
    cout << "\nGantt Chart:\n";

    // Print processes and calculate CT
    for (int i = 0; i < n; i++) {
        if (time < p[i].at) {
            cout << "| IDLE ";
            time = p[i].at;
        }

        cout << "| P" << p[i].pid << " ";
        time += p[i].bt;
        p[i].ct = time;
    }
    cout << "|\n";

    // Print timeline
    int timeline_time = 0;
    cout << timeline_time << " ";
    for (int i = 0; i < n; i++) {
        if (timeline_time < p[i].at) {
            timeline_time = p[i].at;
            cout << timeline_time << " ";
        }
        timeline_time += p[i].bt;
        cout << timeline_time << " ";
    }

    float totalWT = 0, totalTAT = 0;
    cout << "\n\nProcess\tAT\tBT\tCT\tTAT\tWT\n";

    for (int i = 0; i < n; i++) {
        p[i].tat = p[i].ct - p[i].at;
        p[i].wt = p[i].tat - p[i].bt;

        totalWT += p[i].wt;
        totalTAT += p[i].tat;

        cout << "P" << p[i].pid << "\t"
             << p[i].at << "\t"
             << p[i].bt << "\t"
             << p[i].ct << "\t"
             << p[i].tat << "\t"
             << p[i].wt << endl;
    }

    cout << "\nAverage Waiting Time = " << (float)totalWT / n;
    cout << "\nAverage Turnaround Time = " << (float)totalTAT / n << endl;

    return 0;
}