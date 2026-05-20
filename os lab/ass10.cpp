#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>
#include <string>

using namespace std;

struct Block {
    int start;
    int size;
    bool isFree;
    int processId;
};

class BuddySystem {
    int totalSize;
    vector<Block> memory;

public:
    BuddySystem(int size) {
        totalSize = size;
        memory.push_back({0, size, true, -1});
    }

    void allocate(int pId, int req) {
        int n = ceil(log2(req));
        int sizeNeeded = pow(2, n);
        int targetIdx = -1;

        // Find the best-fitting free block
        for (int i = 0; i < memory.size(); i++) {
            if (memory[i].isFree && memory[i].size >= sizeNeeded) {
                if (targetIdx == -1 || memory[i].size < memory[targetIdx].size) {
                    targetIdx = i;
                }
            }
        }

        if (targetIdx == -1) {
            cout << "P" << pId << " (" << req << " KB): Allocation Failed!\n";
            return;
        }

        // Split the block until it's the right size
        while (memory[targetIdx].size > sizeNeeded) {
            int newSize = memory[targetIdx].size / 2;
            int startAddr = memory[targetIdx].start;
            
            memory[targetIdx].size = newSize;
            // Insert the new "buddy" right after the current block
            memory.insert(memory.begin() + targetIdx + 1, {startAddr + newSize, newSize, true, -1});
        }

        memory[targetIdx].isFree = false;
        memory[targetIdx].processId = pId;
        cout << "P" << pId << " (" << req << " KB): Allocated at " << memory[targetIdx].start << " (Block: " << memory[targetIdx].size << " KB)\n";
    }

    void display() {
        cout << "\n" << left << setw(10) << "Start" << setw(10) << "Size" << "Status" << endl;
        cout << "-----------------------------" << endl;
        for (const auto& b : memory) {
            string status = b.isFree ? "Free" : "P" + to_string(b.processId);
            cout << left << setw(10) << b.start << setw(10) << b.size << status << endl;
        }
    }
};

int main() {
    int memSize;
    cout << "Enter total memory size (power of 2, e.g., 1024): ";
    cin >> memSize;

    BuddySystem bs(memSize);

    int p1, p2, p3;
    cout << "Enter size for P1: "; cin >> p1;
    bs.allocate(1, p1);

    cout << "Enter size for P2: "; cin >> p2;
    bs.allocate(2, p2);

    cout << "Enter size for P3: "; cin >> p3;
    bs.allocate(3, p3);

    // This will now show automatically
    bs.display();

    return 0;
}