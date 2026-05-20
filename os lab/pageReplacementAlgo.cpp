

#include <iostream>
using namespace std;

int pages[50], frames[10], n, capacity;

void display() {
    for (int i = 0; i < capacity; i++) {
        if (frames[i] == -1)
            cout << " - ";
        else
            cout << " " << frames[i] << " ";
    }
    cout << endl;
}

bool isPresent(int page) {
    for (int i = 0; i < capacity; i++)
        if (frames[i] == page)
            return true;
    return false;
}

void fifo() {
    for (int i = 0; i < capacity; i++) frames[i] = -1;

    int faults = 0, pointer = 0;

    cout << "\n--- FIFO ---\n";
    for (int i = 0; i < n; i++) {
        cout << "Page " << pages[i] << " : ";
        if (!isPresent(pages[i])) {
            frames[pointer] = pages[i];
            pointer = (pointer + 1) % capacity;
            faults++;
            cout << "FAULT  -> ";
        } else {
            cout << "HIT    -> ";
        }
        display();
    }
    cout << "Total Page Faults: " << faults << endl;
    cout << "Total Page Hits  : " << n - faults << endl;
}

void lru() {
    for (int i = 0; i < capacity; i++) frames[i] = -1;
    int lastUsed[10] = {0};
    int faults = 0;

    cout << "\n--- LRU ---\n";
    for (int i = 0; i < n; i++) {
        cout << "Page " << pages[i] << " : ";

        if (!isPresent(pages[i])) {
            // Find empty slot first
            int replaceIdx = -1;
            for (int j = 0; j < capacity; j++) {
                if (frames[j] == -1) {
                    replaceIdx = j;
                    break;
                }
            }

            // No empty slot — find least recently used
            if (replaceIdx == -1) {
                int lruTime = i;
                for (int j = 0; j < capacity; j++) {
                    if (lastUsed[j] < lruTime) {
                        lruTime = lastUsed[j];
                        replaceIdx = j;
                    }
                }
            }

            frames[replaceIdx] = pages[i];
            lastUsed[replaceIdx] = i;
            faults++;
            cout << "FAULT  -> ";
        } else {
            // Update last used time
            for (int j = 0; j < capacity; j++)
                if (frames[j] == pages[i])
                    lastUsed[j] = i;
            cout << "HIT    -> ";
        }
        display();
    }
    cout << "Total Page Faults: " << faults << endl;
    cout << "Total Page Hits  : " << n - faults << endl;
}

void optimal() {
    for (int i = 0; i < capacity; i++) frames[i] = -1;
    int faults = 0;

    cout << "\n--- OPTIMAL ---\n";
    for (int i = 0; i < n; i++) {
        cout << "Page " << pages[i] << " : ";

        if (!isPresent(pages[i])) {
            // Find empty slot first
            int replaceIdx = -1;
            for (int j = 0; j < capacity; j++) {
                if (frames[j] == -1) {
                    replaceIdx = j;
                    break;
                }
            }

            // No empty slot — find page used farthest in future
            if (replaceIdx == -1) {
                int farthest = -1;
                for (int j = 0; j < capacity; j++) {
                    int k;
                    for (k = i + 1; k < n; k++)
                        if (frames[j] == pages[k])
                            break;
                    // k = next use position (n means never used again)
                    if (k > farthest) {
                        farthest = k;
                        replaceIdx = j;
                    }
                }
            }

            frames[replaceIdx] = pages[i];
            faults++;
            cout << "FAULT  -> ";
        } else {
            cout << "HIT    -> ";
        }
        display();
    }
    cout << "Total Page Faults: " << faults << endl;
    cout << "Total Page Hits  : " << n - faults << endl;
}

int main() {
    cout << "Enter number of pages: ";
    cin >> n;
    cout << "Enter reference string: ";
    for (int i = 0; i < n; i++)
        cin >> pages[i];
    cout << "Enter number of frames: ";
    cin >> capacity;

    int choice;
    do {
        cout << "\n--- MENU ---\n";
        cout << "1. FIFO\n2. LRU\n3. Optimal\n4. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: fifo(); break;
            case 2: lru(); break;
            case 3: optimal(); break;
            case 4: cout << "Exiting.\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 4);

    return 0;
}