#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Structure to store process info
struct Process {
    int pid;        // Process number
    int arrival;    // Arrival time
    int burst;      // Burst time
    int priority;   // Priority (lower number = higher priority)
    int start;      // Start time
    int completion; // Completion time
    int waiting;    // Waiting time
    int turnaround; // Turnaround time
};

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    vector<Process> proc(n);

    // Input process data
    for (int i = 0; i < n; i++) {
        proc[i].pid = i + 1;
        cout << "Enter arrival time, burst time and priority for P" << i + 1 << ": ";
        cin >> proc[i].arrival >> proc[i].burst >> proc[i].priority;
    }

    // Sort processes by priority (then by arrival if same priority)
    sort(proc.begin(), proc.end(), [](Process a, Process b){
        if(a.priority == b.priority)
            return a.arrival < b.arrival;
        return a.priority < b.priority;
    });

    int currentTime = 0;
    float totalWT = 0, totalTAT = 0;

    // Calculate start, completion, waiting, turnaround times
    for (int i = 0; i < n; i++) {
        proc[i].start = max(currentTime, proc[i].arrival);
        proc[i].completion = proc[i].start + proc[i].burst;
        proc[i].turnaround = proc[i].completion - proc[i].arrival;
        proc[i].waiting = proc[i].turnaround - proc[i].burst;

        totalWT += proc[i].waiting;
        totalTAT += proc[i].turnaround;

        currentTime = proc[i].completion; // Update current time
    }

    // Display Gantt Chart
    cout << "\nGantt Chart:\n";
    for (int i = 0; i < n; i++) {
        cout << "| P" << proc[i].pid << " ";
    }
    cout << "|\n";

    cout << proc[0].start;
    for (int i = 0; i < n; i++) {
        cout << "\t" << proc[i].completion;
    }
    cout << "\n";

    // Display detailed table
    cout << "\nProcess\tArrival\tBurst\tPriority\tStart\tCompletion\tTurnaround\tWaiting\n";
    for (int i = 0; i < n; i++) {
        cout << proc[i].pid << "\t" 
             << proc[i].arrival << "\t" 
             << proc[i].burst << "\t" 
             << proc[i].priority << "\t\t" 
             << proc[i].start << "\t" 
             << proc[i].completion << "\t\t" 
             << proc[i].turnaround << "\t\t" 
             << proc[i].waiting << "\n";
    }

    cout << "\nAverage Waiting Time: " << totalWT / n;
    cout << "\nAverage Turnaround Time: " << totalTAT / n << "\n";

    return 0;
}