#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n, r;
    cout << "Enter number of processes: ";      cin >> n;
    cout << "Enter number of resource types: "; cin >> r;

    vector<vector<int>> alloc(n, vector<int>(r));
    vector<vector<int>> request(n, vector<int>(r));
    vector<int>         avail(r);
    vector<bool>        finish(n, false);

    cout << "Enter Allocation Matrix:\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < r; j++)
            cin >> alloc[i][j];

    cout << "Enter Request Matrix:\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < r; j++)
            cin >> request[i][j];

    cout << "Enter Available Resources:\n";
    for (int i = 0; i < r; i++)
        cin >> avail[i];

    // process with no allocation cannot be in deadlock
    for (int i = 0; i < n; i++) {
        bool hasAlloc = false;
        for (int j = 0; j < r; j++)
            if (alloc[i][j] != 0) { hasAlloc = true; break; }
        if (!hasAlloc) finish[i] = true;
    }

    vector<int> work = avail;
    vector<int> safeSeq;

    // detection loop
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            if (finish[i]) continue;

            // check if request <= work
            bool possible = true;
            for (int j = 0; j < r; j++)
                if (request[i][j] > work[j]) { possible = false; break; }

            if (possible) {
                for (int j = 0; j < r; j++)
                    work[j] += alloc[i][j];    // release resources
                finish[i] = true;
                safeSeq.push_back(i);
            }
        }
    }

    // print table
    cout << "\nProcess\tAllocation\tRequest\t\tStatus\n";
    cout << "-------------------------------------------------------\n";

    vector<int> deadlocked;
    for (int i = 0; i < n; i++) {
        cout << "P" << i << "\t";
        for (int j = 0; j < r; j++) cout << alloc[i][j] << " ";
        cout << "\t\t";
        for (int j = 0; j < r; j++) cout << request[i][j] << " ";
        cout << "\t\t";

        if (finish[i]) {
            cout << "Safe\n";
        } else {
            cout << "DEADLOCKED\n";
            deadlocked.push_back(i);
        }
    }

    // result
    if (!deadlocked.empty()) {
        cout << "\nRESULT: DEADLOCK DETECTED\n";
        cout << "Deadlocked Processes: ";
        for (int p : deadlocked) cout << "P" << p << " ";
        cout << "\n";
    } else {
        cout << "\nRESULT: NO DEADLOCK\n";
        cout << "Safe Sequence: ";
        for (int i = 0; i < safeSeq.size(); i++)
            cout << "P" << safeSeq[i] << (i == safeSeq.size()-1 ? "\n" : " -> ");
    }

    return 0;
}