#include <iostream>
#include <string>

using namespace std;

class Semaphore {
    int value;

public:
    Semaphore(int initialValue) {
        value = initialValue;
    }

    bool wait() {
        if (value > 0) {
            value--;
            return true;
        }
        return false;
    }

    void signal() {
        value++;
    }

    int getValue() const {
        return value;
    }
};

class ReaderWriterProblem {
    Semaphore mutex;
    Semaphore writeLock;
    int readCount;
    int sharedData;
    bool writerActive;

public:
    ReaderWriterProblem() : mutex(1), writeLock(1) {
        readCount = 0;
        sharedData = 0;
        writerActive = false;
    }

    void startReading(int readerId) {
        if (!mutex.wait()) {
            cout << "Reader " << readerId << " is waiting for mutex.\n";
            return;
        }

        readCount++;

        if (readCount == 1) {
            if (!writeLock.wait()) {
                readCount--;
                mutex.signal();
                cout << "Reader " << readerId << " is waiting because writer is active.\n";
                return;
            }
        }

        mutex.signal();

        cout << "Reader " << readerId << " starts reading.\n";
        cout << "Reader " << readerId << " reads shared data = " << sharedData << "\n";
        cout << "Active Readers = " << readCount << "\n";
    }

    void stopReading(int readerId) {
        if (readCount == 0) {
            cout << "No reader is currently reading.\n";
            return;
        }

        mutex.wait();
        readCount--;
        cout << "Reader " << readerId << " stops reading.\n";

        if (readCount == 0) {
            writeLock.signal();
            cout << "No active reader. Writer can enter now.\n";
        }

        mutex.signal();
    }

    void startWriting(int writerId, int newValue) {
        if (!writeLock.wait()) {
            cout << "Writer " << writerId << " is waiting because resource is busy.\n";
            return;
        }

        writerActive = true;
        cout << "Writer " << writerId << " starts writing.\n";
        sharedData = newValue;
        cout << "Writer " << writerId << " writes shared data = " << sharedData << "\n";
    }

    void stopWriting(int writerId) {
        if (!writerActive) {
            cout << "No writer is currently writing.\n";
            return;
        }

        writerActive = false;
        writeLock.signal();
        cout << "Writer " << writerId << " stops writing.\n";
    }

    void displayStatus() const {
        cout << "\nCurrent Status\n";
        cout << "Shared Data     = " << sharedData << "\n";
        cout << "Active Readers  = " << readCount << "\n";
        cout << "Writer Active   = " << (writerActive ? "Yes" : "No") << "\n";
        cout << "Mutex Value     = " << mutex.getValue() << "\n";
        cout << "WriteLock Value = " << writeLock.getValue() << "\n";
    }
};

int main() {
    ReaderWriterProblem system;
    int choice;

    cout << "Reader-Writer Problem using Mutex and Semaphore\n";
    cout << "------------------------------------------------------------\n";

    do {
        cout << "\nMenu\n";
        cout << "1. Start Reading\n";
        cout << "2. Stop Reading\n";
        cout << "3. Start Writing\n";
        cout << "4. Stop Writing\n";
        cout << "5. Display Status\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) {
            int readerId;
            cout << "Enter Reader ID: ";
            cin >> readerId;
            system.startReading(readerId);
        } else if (choice == 2) {
            int readerId;
            cout << "Enter Reader ID: ";
            cin >> readerId;
            system.stopReading(readerId);
        } else if (choice == 3) {
            int writerId, newValue;
            cout << "Enter Writer ID: ";
            cin >> writerId;
            cout << "Enter new value to write: ";
            cin >> newValue;
            system.startWriting(writerId, newValue);
        } else if (choice == 4) {
            int writerId;
            cout << "Enter Writer ID: ";
            cin >> writerId;
            system.stopWriting(writerId);
        } else if (choice == 5) {
            system.displayStatus();
        } else if (choice == 6) {
            cout << "Program terminated.\n";
        } else {
            cout << "Invalid choice.\n";
        }
    } while (choice != 6);

    return 0;
}
