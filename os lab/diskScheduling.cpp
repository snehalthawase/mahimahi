#include <iostream>
#include <algorithm>
using namespace std;

int arr[50], n, head;

void fcfs() {
    int seek = 0;
    int current = head;

    cout << "\n--- FCFS ---\n";
    cout << "Sequence: " << current;

    for (int i = 0; i < n; i++) {
        seek += abs(arr[i] - current);
        current = arr[i];
        cout << " -> " << current;
    }

    cout << "\nTotal Seek Time: " << seek << endl;
}

void sstf() {
    int seek = 0;
    int current = head;
    bool visited[50] = {false};

    cout << "\n--- SSTF ---\n";
    cout << "Sequence: " << current;

    for (int i = 0; i < n; i++) {
        int minDist = 99999, idx = -1;

        for (int j = 0; j < n; j++) {
            if (!visited[j] && abs(arr[j] - current) < minDist) {
                minDist = abs(arr[j] - current);
                idx = j;
            }
        }

        visited[idx] = true;
        seek += minDist;
        current = arr[idx];
        cout << " -> " << current;
    }

    cout << "\nTotal Seek Time: " << seek << endl;
}

void scan() {
    int seek = 0;
    int current = head;
    int diskSize = 200;

    int left[50], right[50];
    int lCount = 0, rCount = 0;

    // Separate requests into left and right of head
    for (int i = 0; i < n; i++) {
        if (arr[i] < current)
            left[lCount++] = arr[i];
        else
            right[rCount++] = arr[i];
    }

    // Sort both
    sort(left, left + lCount);
    sort(right, right + rCount);

    cout << "\n--- SCAN (moving left first) ---\n";
    cout << "Sequence: " << current;

    // Go left first (down to 0)
    for (int i = lCount - 1; i >= 0; i--) {
        seek += abs(left[i] - current);
        current = left[i];
        cout << " -> " << current;
    }

    // Hit 0
    seek += abs(0 - current);
    current = 0;
    cout << " -> " << current;

    // Go right
    for (int i = 0; i < rCount; i++) {
        seek += abs(right[i] - current);
        current = right[i];
        cout << " -> " << current;
    }

    cout << "\nTotal Seek Time: " << seek << endl;
}

void cscan() {
    int seek = 0;
    int current = head;
    int diskSize = 200;

    int left[50], right[50];
    int lCount = 0, rCount = 0;

    for (int i = 0; i < n; i++) {
        if (arr[i] < current)
            left[lCount++] = arr[i];
        else
            right[rCount++] = arr[i];
    }

    sort(left, left + lCount);
    sort(right, right + rCount);

    cout << "\n--- C-SCAN ---\n";
    cout << "Sequence: " << current;

    // Go right first
    for (int i = 0; i < rCount; i++) {
        seek += abs(right[i] - current);
        current = right[i];
        cout << " -> " << current;
    }

    // Jump to end then wrap to 0
    seek += abs((diskSize - 1) - current);
    current = diskSize - 1;
    cout << " -> " << current;

    seek += (diskSize - 1); // jump from 199 to 0
    current = 0;
    cout << " -> " << current;

    // Serve left side
    for (int i = 0; i < lCount; i++) {
        seek += abs(left[i] - current);
        current = left[i];
        cout << " -> " << current;
    }

    cout << "\nTotal Seek Time: " << seek << endl;
}

int main() {
    cout << "Enter number of requests: ";
    cin >> n;
    cout << "Enter request sequence: ";
    for (int i = 0; i < n; i++)
        cin >> arr[i];
    cout << "Enter initial head position: ";
    cin >> head;

    int choice;
    do {
        cout << "\n--- MENU ---\n";
        cout << "1. FCFS\n2. SSTF\n3. SCAN\n4. C-SCAN\n5. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: fcfs();  break;
            case 2: sstf();  break;
            case 3: scan();  break;
            case 4: cscan(); break;
            case 5: cout << "Exiting.\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 5);

    return 0;
}