#include <iostream>
#include <vector>
#include <iomanip>

using namespace std;

struct Block {
    int id;
    int size;
    int originalSize;
    int processId = -1; // -1 means free
};

struct Process {
    int id;
    int size;
    int allocatedBlock = -1; // -1 means not allocated
};

// --- Helper to Display Results ---
void display(const vector<Block>& blocks, const vector<Process>& processes) {
    cout << "\n" << left << setw(12) << "Process No." << setw(15) << "Process Size" << setw(12) << "Block No." << "Status" << endl;
    cout << "------------------------------------------------------------" << endl;
    for (const auto& p : processes) {
        cout << "P" << left << setw(11) << p.id << setw(15) << p.size;
        if (p.allocatedBlock != -1) {
            cout << setw(12) << p.allocatedBlock << "Allocated" << endl;
        } else {
            cout << setw(12) << "---" << "Not Allocated" << endl;
        }
    }
}

// --- 1. First Fit ---
void firstFit(vector<Block> blocks, vector<Process> processes) {
    for (auto& p : processes) {
        for (auto& b : blocks) {
            if (b.processId == -1 && b.size >= p.size) {
                b.processId = p.id;
                p.allocatedBlock = b.id;
                break;
            }
        }
    }
    display(blocks, processes);
}

// --- 2. Best Fit ---
void bestFit(vector<Block> blocks, vector<Process> processes) {
    for (auto& p : processes) {
        int bestIdx = -1;
        for (int i = 0; i < blocks.size(); i++) {
            if (blocks[i].processId == -1 && blocks[i].size >= p.size) {
                if (bestIdx == -1 || blocks[i].size < blocks[bestIdx].size) {
                    bestIdx = i;
                }
            }
        }
        if (bestIdx != -1) {
            blocks[bestIdx].processId = p.id;
            processes[p.id - 1].allocatedBlock = blocks[bestIdx].id;
        }
    }
    display(blocks, processes);
}

// --- 3. Worst Fit ---
void worstFit(vector<Block> blocks, vector<Process> processes) {
    for (auto& p : processes) {
        int worstIdx = -1;
        for (int i = 0; i < blocks.size(); i++) {
            if (blocks[i].processId == -1 && blocks[i].size >= p.size) {
                if (worstIdx == -1 || blocks[i].size > blocks[worstIdx].size) {
                    worstIdx = i;
                }
            }
        }
        if (worstIdx != -1) {
            blocks[worstIdx].processId = p.id;
            processes[p.id - 1].allocatedBlock = blocks[worstIdx].id;
        }
    }
    display(blocks, processes);
}

// --- 4. Next Fit ---
void nextFit(vector<Block> blocks, vector<Process> processes) {
    int lastIdx = 0;
    int n = blocks.size();
    for (auto& p : processes) {
        int count = 0;
        while (count < n) {
            if (blocks[lastIdx].processId == -1 && blocks[lastIdx].size >= p.size) {
                blocks[lastIdx].processId = p.id;
                p.allocatedBlock = blocks[lastIdx].id;
                break;
            }
            lastIdx = (lastIdx + 1) % n;
            count++;
        }
    }
    display(blocks, processes);
}

int main() {
    int bCount, pCount;
    cout << "Enter number of memory blocks: ";
    cin >> bCount;
    vector<Block> blocks(bCount);
    for (int i = 0; i < bCount; i++) {
        blocks[i].id = i + 1;
        cout << "Enter size of block " << i + 1 << ": ";
        cin >> blocks[i].size;
        blocks[i].originalSize = blocks[i].size;
    }

    cout << "\nEnter number of processes: ";
    cin >> pCount;
    vector<Process> processes(pCount);
    for (int i = 0; i < pCount; i++) {
        processes[i].id = i + 1;
        cout << "Enter size of process " << i + 1 << ": ";
        cin >> processes[i].size;
    }

    int choice;
    do {
        cout << "\n--- MEMORY MANAGEMENT MENU ---";
        cout << "\n1. First Fit\n2. Best Fit\n3. Worst Fit\n4. Next Fit\n5. Exit\nChoice: ";
        cin >> choice;

        switch (choice) {
            case 1: firstFit(blocks, processes); break;
            case 2: bestFit(blocks, processes); break;
            case 3: worstFit(blocks, processes); break;
            case 4: nextFit(blocks, processes); break;
        }
    } while (choice != 5);

    return 0;
}