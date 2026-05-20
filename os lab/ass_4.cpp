#include <iostream>
#include <queue>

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

class ProducerConsumer {
    queue<int> buffer;
    int bufferSize;
    Semaphore mutex;
    Semaphore empty;
    Semaphore full;

public:
    ProducerConsumer(int size) : mutex(1), empty(size), full(0) {
        bufferSize = size;
    }

    void produce(int item) {
        if (!empty.wait()) {
            cout << "Buffer is full. Producer is waiting.\n";
            return;
        }

        if (!mutex.wait()) {
            empty.signal();
            cout << "Producer is waiting for mutex.\n";
            return;
        }

        buffer.push(item);
        cout << "Producer produced item: " << item << "\n";

        mutex.signal();
        full.signal();
    }

    void consume() {
        if (!full.wait()) {
            cout << "Buffer is empty. Consumer is waiting.\n";
            return;
        }

        if (!mutex.wait()) {
            full.signal();
            cout << "Consumer is waiting for mutex.\n";
            return;
        }

        int item = buffer.front();
        buffer.pop();
        cout << "Consumer consumed item: " << item << "\n";

        mutex.signal();
        empty.signal();
    }

    void displayBuffer() const {
        queue<int> temp = buffer;

        cout << "\nCurrent Buffer: ";
        if (temp.empty()) {
            cout << "Empty";
        } else {
            while (!temp.empty()) {
                cout << temp.front() << " ";
                temp.pop();
            }
        }

        cout << "\nBuffer Capacity = " << bufferSize;
        cout << "\nFilled Slots    = " << full.getValue();
        cout << "\nEmpty Slots     = " << empty.getValue();
        cout << "\nMutex Value     = " << mutex.getValue() << "\n";
    }
};

int main() {
    int size, choice;

    cout << "Producer-Consumer Problem using Mutex and Semaphore\n";
    cout << "------------------------------------------------------------\n";
    cout << "Enter buffer size: ";
    cin >> size;

    if (size <= 0) {
        cout << "Buffer size must be greater than zero.\n";
        return 0;
    }

    ProducerConsumer system(size);

    do {
        cout << "\nMenu\n";
        cout << "1. Produce Item\n";
        cout << "2. Consume Item\n";
        cout << "3. Display Buffer\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) {
            int item;
            cout << "Enter item to produce: ";
            cin >> item;
            system.produce(item);
        } else if (choice == 2) {
            system.consume();
        } else if (choice == 3) {
            system.displayBuffer();
        } else if (choice == 4) {
            cout << "Program terminated.\n";
        } else {
            cout << "Invalid choice.\n";
        }
    } while (choice != 4);

    return 0;
}