#include <iostream>
#include <vector>
using namespace std;

struct Process {
    int pid, at, bt, ct, tat, wt;
    int priority;
    bool completed;
};

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    vector<Process> p(n);
    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        cout << "Enter AT, BT and Priority for P" << i + 1 << ": ";
        cin >> p[i].at >> p[i].bt >> p[i].priority;
        p[i].completed = false;
    }

    int time = 0, completed = 0;

    cout << "\nGantt Chart:\n" << time;

    while (completed < n) {

        // find highest priority process that has arrived
        int idx         = -1;
        int minPriority = 1e9;
        for (int i = 0; i < n; i++) {
            if (p[i].at <= time && !p[i].completed) {
                if (p[i].priority < minPriority) {
                    minPriority = p[i].priority;
                    idx = i;
                }
                // tie-breaker → earlier arrival
                else if (p[i].priority == minPriority) {
                    if (p[i].at < p[idx].at)
                        idx = i;
                }
            }
        }

        if (idx != -1) {
            time       += p[idx].bt;
            p[idx].ct   = time;
            p[idx].tat  = p[idx].ct  - p[idx].at;
            p[idx].wt   = p[idx].tat - p[idx].bt;
            p[idx].completed = true;
            completed++;
            cout << " | P" << p[idx].pid << " | " << time;
        } else {
            time++;                         // CPU idle
            cout << " | IDLE | " << time;
        }
    }

    // Table
    float totalTAT = 0, totalWT = 0;
    cout << "\n\nProcess\tAT\tBT\tPR\tCT\tTAT\tWT\n";
    for (int i = 0; i < n; i++) {
        totalTAT += p[i].tat;
        totalWT  += p[i].wt;
        cout << "P" << p[i].pid  << "\t"
             << p[i].at          << "\t"
             << p[i].bt          << "\t"
             << p[i].priority    << "\t"
             << p[i].ct          << "\t"
             << p[i].tat         << "\t"
             << p[i].wt          << "\n";
    }

    cout << "\nAverage TAT = " << totalTAT / n;
    cout << "\nAverage WT  = " << totalWT  / n << "\n";

    return 0;
}