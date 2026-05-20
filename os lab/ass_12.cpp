#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>

using namespace std;

// Structure for Segment Table
struct Segment {
    int limit;
    int base;
};

void performPaging() {
    int logicalAddr, pageSize, physicalMemorySize;
    
    cout << "\n--- PAGING SIMULATION ---" << endl;
    cout << "Enter Logical Address: ";
    cin >> logicalAddr;
    cout << "Enter Page Size (in bytes): ";
    cin >> pageSize;
    cout << "Enter Physical Memory Size (in bytes): ";
    cin >> physicalMemorySize;

    int pageNumber = logicalAddr / pageSize;
    int offset = logicalAddr % pageSize;
    int totalFrames = physicalMemorySize / pageSize;

    cout << "\n[Step 1] Logical Address Split: Page No = " << pageNumber << ", Offset = " << offset << endl;

    int frameNo;
    cout << "Enter Frame Number for Page " << pageNumber << " (0 to " << totalFrames - 1 << "): ";
    cin >> frameNo;

    if (frameNo >= totalFrames) {
        cout << "Error: Invalid Frame Number! Exceeds Physical Memory." << endl;
    } else {
        int physicalAddr = (frameNo * pageSize) + offset;
        cout << "SUCCESS: Physical Address is: " << physicalAddr << endl;
    }
}

void performSegmentation() {
    int segmentCount, logicalAddr, segNo, offset;
    
    cout << "\n--- SEGMENTATION SIMULATION ---" << endl;
    cout << "Enter number of segments: ";
    cin >> segmentCount;

    vector<Segment> segmentTable(segmentCount);
    for (int i = 0; i < segmentCount; i++) {
        cout << "Enter Base Address and Limit for Segment " << i << ": ";
        cin >> segmentTable[i].base >> segmentTable[i].limit;
    }

    cout << "\nEnter Logical Address to translate (SegmentNo Offset): ";
    cin >> segNo >> offset;

    if (segNo >= segmentCount) {
        cout << "Error: Invalid Segment Number!" << endl;
    } else if (offset >= segmentTable[segNo].limit) {
        cout << "CRITICAL ERROR: Segment Limit Exceeded (Trap/Exception)!" << endl;
    } else {
        int physicalAddr = segmentTable[segNo].base + offset;
        cout << "SUCCESS: Physical Address is: " << physicalAddr << endl;
    }
}

int main() {
    int choice;
    do {
        cout << "\n========================================" << endl;
        cout << "   ADDRESS TRANSLATION MENU" << endl;
        cout << "========================================" << endl;
        cout << "1. Paging Translation" << endl;
        cout << "2. Segmentation Translation" << endl;
        cout << "3. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: performPaging(); break;
            case 2: performSegmentation(); break;
            case 3: cout << "Exiting..." << endl; break;
            default: cout << "Invalid Choice!" << endl;
        }
    } while (choice != 3);

    return 0;
}