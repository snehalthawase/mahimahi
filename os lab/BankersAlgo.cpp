#include <iostream>
#include <vector>
#include <iomanip>

using namespace std;

void displayTable(int n, int r, const vector<vector<int>>& alloc, const vector<vector<int>>& max_need, const vector<vector<int>>& need) {
    cout << "\n-------------------- Current System State --------------------\n";
    cout << "Proc\tAllocation\tMax\t\tNeed\n";
    cout << "    \t";
    for(int k=0; k<3; k++) { // Print resource headers
        for(int i=0; i<r; i++) cout << (char)('A'+i) << " ";
        cout << "\t";
    }
    cout << "\n--------------------------------------------------------------\n";

    for (int i = 0; i < n; i++) {
        cout << "P" << i << "\t";
        for (int j = 0; j < r; j++) cout << alloc[i][j] << " ";
        cout << "\t";
        for (int j = 0; j < r; j++) cout << max_need[i][j] << " ";
        cout << "\t";
        for (int j = 0; j < r; j++) cout << need[i][j] << " ";
        cout << endl;
    }
    cout << "--------------------------------------------------------------\n";
}

int main() {
    int n, r;
    cout << "Enter number of processes: ";
    cin >> n;
    cout << "Enter number of resource types: ";
    cin >> r;

    vector<vector<int>> alloc(n, vector<int>(r));
    vector<vector<int>> max_need(n, vector<int>(r));
    vector<vector<int>> need(n, vector<int>(r));
    vector<int> avail(r);

    cout << "\nEnter Allocation Matrix:\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < r; j++)
            cin >> alloc[i][j];

    cout << "\nEnter Max Matrix:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < r; j++) {
            cin >> max_need[i][j];
            need[i][j] = max_need[i][j] - alloc[i][j];
        }
    }

    cout << "\nEnter Available Resources:\n";
    for (int i = 0; i < r; i++)
        cin >> avail[i];

    // Display the matrices for verification
    displayTable(n, r, alloc, max_need, need);

    vector<bool> finished(n, false);
    vector<int> safeSequence;
    vector<int> work = avail;

    // Safety Algorithm
    for (int count = 0; count < n; count++) {
        bool found = false;
        for (int i = 0; i < n; i++) {
            if (!finished[i]) {
                bool canProceed = true;
                for (int j = 0; j < r; j++) {
                    if (need[i][j] > work[j]) {
                        canProceed = false;
                        break;
                    }
                }

                if (canProceed) {
                    for (int j = 0; j < r; j++)
                        work[j] += alloc[i][j];
                    safeSequence.push_back(i);
                    finished[i] = true;
                    found = true;
                }
            }
        }
        if (!found) break; // Optimization: stop if no process could be finished in a full pass
    }

    if (safeSequence.size() == n) {
        cout << "\nSystem is in a SAFE STATE.\nSafe Sequence: ";
        for (int i = 0; i < n; i++) {
            cout << "P" << safeSequence[i] << (i == n - 1 ? "" : " -> ");
        }
        cout << endl;
    } else {
        cout << "\nSystem is in an UNSAFE STATE! (Potential Deadlock)\n";
    }

    return 0;
}