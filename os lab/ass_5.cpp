#include <iostream>
#include <string>
#include <vector>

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

class DiningPhilosophers {
    int philosopherCount;
    vector<Semaphore> forks;
    vector<bool> eating;
    Semaphore room;

public:
    DiningPhilosophers(int count) : philosopherCount(count), room(count - 1) {
        for (int i = 0; i < philosopherCount; i++) {
            forks.push_back(Semaphore(1));
            eating.push_back(false);
        }
    }

    void startEating(int philosopherId) {
        if (philosopherId < 1 || philosopherId > philosopherCount) {
            cout << "Invalid philosopher number.\n";
            return;
        }

        int index = philosopherId - 1;
        int leftFork = index;
        int rightFork = (index + 1) % philosopherCount;

        if (eating[index]) {
            cout << "Philosopher " << philosopherId << " is already eating.\n";
            return;
        }

        if (!room.wait()) {
            cout << "Philosopher " << philosopherId << " is waiting outside the room.\n";
            return;
        }

        if (!forks[leftFork].wait()) {
            room.signal();
            cout << "Philosopher " << philosopherId << " is waiting for left fork.\n";
            return;
        }

        if (!forks[rightFork].wait()) {
            forks[leftFork].signal();
            room.signal();
            cout << "Philosopher " << philosopherId << " is waiting for right fork.\n";
            return;
        }

        eating[index] = true;
        cout << "Philosopher " << philosopherId << " picked forks "
             << leftFork + 1 << " and " << rightFork + 1 << ".\n";
        cout << "Philosopher " << philosopherId << " starts eating.\n";
    }

    void stopEating(int philosopherId) {
        if (philosopherId < 1 || philosopherId > philosopherCount) {
            cout << "Invalid philosopher number.\n";
            return;
        }

        int index = philosopherId - 1;
        int leftFork = index;
        int rightFork = (index + 1) % philosopherCount;

        if (!eating[index]) {
            cout << "Philosopher " << philosopherId << " is not eating currently.\n";
            return;
        }

        eating[index] = false;
        forks[leftFork].signal();
        forks[rightFork].signal();
        room.signal();

        cout << "Philosopher " << philosopherId << " put down forks "
             << leftFork + 1 << " and " << rightFork + 1 << ".\n";
        cout << "Philosopher " << philosopherId << " starts thinking.\n";
    }

    void displayStatus() const {
        cout << "\nCurrent Status\n";
        cout << "Room Semaphore Value = " << room.getValue() << "\n";

        for (int i = 0; i < philosopherCount; i++) {
            cout << "Philosopher " << i + 1 << " : "
                 << (eating[i] ? "Eating" : "Thinking") << "\n";
        }

        cout << "Fork Status: ";
        for (int i = 0; i < philosopherCount; i++) {
            cout << "F" << i + 1 << "="
                 << (forks[i].getValue() == 1 ? "Free" : "Used") << " ";
        }
        cout << "\n";
    }
};

int main() {
    int philosopherCount, choice;

    cout << "Dining Philosophers Problem using Mutex and Semaphore\n";
    cout << "------------------------------------------------------------\n";
    cout << "Enter number of philosophers: ";
    cin >> philosopherCount;

    if (philosopherCount < 2) {
        cout << "Number of philosophers must be at least 2.\n";
        return 0;
    }

    DiningPhilosophers system(philosopherCount);

    do {
        cout << "\nMenu\n";
        cout << "1. Philosopher Starts Eating\n";
        cout << "2. Philosopher Stops Eating\n";
        cout << "3. Display Status\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) {
            int philosopherId;
            cout << "Enter philosopher number: ";
            cin >> philosopherId;
            system.startEating(philosopherId);
        } else if (choice == 2) {
            int philosopherId;
            cout << "Enter philosopher number: ";
            cin >> philosopherId;
            system.stopEating(philosopherId);
        } else if (choice == 3) {
            system.displayStatus();
        } else if (choice == 4) {
            cout << "Program terminated.\n";
        } else {
            cout << "Invalid choice.\n";
        }
    } while (choice != 4);

    return 0;
}

