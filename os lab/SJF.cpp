#include <iostream>
#include <vector>

using namespace std;

struct Process {
    int pid, at, bt, ct, tat, wt;
    bool completed;
};

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    vector<Process> p(n);

    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        cout << "Enter Arrival Time and Burst Time for P" << i + 1 << ": ";
        cin >> p[i].at >> p[i].bt;
        p[i].completed = false;
    }

    int completed = 0, time = 0;
    float totalWT = 0, totalTAT = 0;

    cout << "\nGantt Chart:\n";
    cout << time;

    while (completed < n) {
        int idx = -1;
        int minBT = 1e9; // Use a large value for comparison

        // Find the process with minimum burst time among those that have arrived
        for (int i = 0; i < n; i++) {
            if (p[i].at <= time && !p[i].completed) {
                if (p[i].bt < minBT) {
                    minBT = p[i].bt;
                    idx = i;
                }
                // If burst times are equal, pick the one with earlier arrival (optional tie-breaker)
                else if (p[i].bt == minBT) {
                    if (p[i].at < p[idx].at) {
                        idx = i;
                    }
                }
            }
        }

        if (idx != -1) {
            // Process found
            time += p[idx].bt;
            p[idx].ct = time;
            p[idx].tat = p[idx].ct - p[idx].at;
            p[idx].wt = p[idx].tat - p[idx].bt;

            totalWT += p[idx].wt;
            totalTAT += p[idx].tat;

            p[idx].completed = true;
            completed++;

            cout << " | P" << p[idx].pid << " | " << time;
        } else {
            // No process has arrived yet, CPU is idle
            time++;
            cout << " | IDLE | " << time;
        }
    }

    cout << "\n\nProcess\tAT\tBT\tCT\tTAT\tWT\n";
    for (int i = 0; i < n; i++) {
        cout << "P" << p[i].pid << "\t"
             << p[i].at << "\t"
             << p[i].bt << "\t"
             << p[i].ct << "\t"
             << p[i].tat << "\t"
             << p[i].wt << endl;
    }

    cout << "\nAverage Waiting Time = " << totalWT / n;
    cout << "\nAverage Turnaround Time = " << totalTAT / n << endl;

    return 0;
}