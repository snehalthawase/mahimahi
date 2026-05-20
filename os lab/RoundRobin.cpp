#include <iostream>
#include <vector>
#include <queue>
#include <iomanip>

using namespace std;

struct Process {
    int id;
    int arrival, burst, remaining, wait, turnaround, completion;
};

struct GanttEntry {
    int processId;
    int start, end;
};

int main() {
    int n, tq;
    cout << "Enter number of processes: ";
    cin >> n;
    cout << "Enter time quantum: ";
    cin >> tq;

    vector<Process> p(n);
    for (int i = 0; i < n; i++) {
        p[i].id = i + 1;
        cout << "Enter Arrival and Burst for P" << p[i].id << ": ";
        cin >> p[i].arrival >> p[i].burst;
        p[i].remaining = p[i].burst;
    }

    int currentTime = 0, completed = 0;
    queue<int> q;
    vector<bool> inQueue(n, false);
    vector<GanttEntry> gantt;

    // Initial check for processes arriving at time 0
    for(int i = 0; i < n; i++) {
        if(p[i].arrival <= currentTime) {
            q.push(i);
            inQueue[i] = true;
        }
    }

    while (completed < n) {
        if (q.empty()) {
            currentTime++;
            for(int i = 0; i < n; i++) {
                if(p[i].arrival <= currentTime && !inQueue[i] && p[i].remaining > 0) {
                    q.push(i);
                    inQueue[i] = true;
                }
            }
            continue;
        }

        int i = q.front();
        q.pop();

        int exec = min(p[i].remaining, tq);
        gantt.push_back({p[i].id, currentTime, currentTime + exec});
        
        currentTime += exec;
        p[i].remaining -= exec;

        // Check for new arrivals during execution
        for (int j = 0; j < n; j++) {
            if (p[j].arrival <= currentTime && p[j].remaining > 0 && !inQueue[j] && j != i) {
                q.push(j);
                inQueue[j] = true;
            }
        }

        if (p[i].remaining > 0) {
            q.push(i); // Re-add current process to end of queue
        } else {
            p[i].completion = currentTime;
            p[i].turnaround = p[i].completion - p[i].arrival;
            p[i].wait = p[i].turnaround - p[i].burst;
            completed++;
            inQueue[i] = false;
        }
    }

    // Improved Gantt Chart Visualization
    cout << "\nGantt Chart:\n ";
    for (auto g : gantt) cout << "----";
    cout << "\n|";
    for (auto g : gantt) cout << " P" << g.processId << " |";
    cout << "\n ";
    for (auto g : gantt) cout << "----";
    cout << "\n0";
    for (auto g : gantt) cout << setw(4) << g.end;
    cout << "\n";

    float totalWait = 0, totalTAT = 0;
    cout << "\nProc\tArr\tBurst\tWait\tTAT\n";
    for (int i = 0; i < n; i++) {
        totalWait += p[i].wait;
        totalTAT += p[i].turnaround;
        cout << p[i].id << "\t" << p[i].arrival << "\t" << p[i].burst << "\t"
             << p[i].wait << "\t" << p[i].turnaround << endl;
    }

    cout << "\nAverage Waiting Time: " << (totalWait / n);
    cout << "\nAverage Turnaround Time: " << (totalTAT / n) << endl;

    return 0;
}