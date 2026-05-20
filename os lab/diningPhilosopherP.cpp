#include <iostream>
#include <vector>
using namespace std;

// ── Semaphore ────────────────────────────────────────────
class Semaphore {
    int value;
public:
    Semaphore(int v) : value(v) {}

    bool wait() {
        if (value > 0) { value--; return true; }
        return false;
    }
    void signal()         { value++; }
    int  getValue() const { return value; }
};

// ── DiningPhilosophers ───────────────────────────────────
class DiningPhilosophers {
    int               n;
    vector<Semaphore> fork;
    vector<bool>      eating;
    Semaphore         room;

public:
    DiningPhilosophers(int count) : n(count), room(count - 1) {
        for (int i = 0; i < n; i++) {
            fork.push_back(Semaphore(1));
            eating.push_back(false);
        }
    }

    void startEating(int id) {
        int left  = id;              // ✅ left  fork = id
        int right = (id + 1) % n;   // ✅ right fork = (id+1) % n

        if (!room.wait()) {
            cout << "Philosopher " << id << " waiting outside room.\n";
            return;
        }

        if (!fork[left].wait()) {
            room.signal();
            cout << "Philosopher " << id << " waiting for left fork.\n";
            return;
        }

        if (!fork[right].wait()) {
            fork[left].signal();
            room.signal();
            cout << "Philosopher " << id << " waiting for right fork.\n";
            return;
        }

        eating[id] = true;           // ✅ eating[id]
        cout << "Philosopher " << id << " picked fork " << left
             << " and fork " << right << ".\n";
        cout << "Philosopher " << id << " is eating.\n";
    }

    void stopEating(int id) {
        int left  = id;
        int right = (id + 1) % n;

        if (!eating[id]) {           // ✅ eating[id]
            cout << "Philosopher " << id << " is not eating.\n";
            return;
        }

        eating[id] = false;          // ✅ eating[id]
        fork[left].signal();
        fork[right].signal();
        room.signal();

        cout << "Philosopher " << id << " put down fork " << left
             << " and fork " << right << ".\n";
        cout << "Philosopher " << id << " is thinking.\n";
    }

    void displayStatus() const {
        cout << "\n--- Status ---\n";
        cout << "Room semaphore = " << room.getValue() << "\n";
        for (int i = 0; i < n; i++)
            cout << "Philosopher " << i << " : "
                 << (eating[i] ? "Eating" : "Thinking") << "\n";
        cout << "Forks : ";
        for (int i = 0; i < n; i++)
            cout << "F" << i << "=" << (fork[i].getValue() == 1 ? "Free" : "Used") << " ";
        cout << "\n";
    }
};

// ── main ─────────────────────────────────────────────────
int main() {
    int n, choice;

    cout << "Dining Philosophers Problem\n";
    cout << "---------------------------\n";
    cout << "Enter number of philosophers: ";
    cin >> n;

    if (n < 2) { cout << "Need at least 2.\n"; return 0; }

    DiningPhilosophers dp(n);

    do {
        cout << "\n1. Start Eating\n2. Stop Eating\n3. Status\n4. Exit\nChoice: ";
        cin >> choice;

        if (choice == 1) {
            int id; cout << "Philosopher ID (0 to " << n - 1 << "): "; cin >> id;
            dp.startEating(id);

        } else if (choice == 2) {
            int id; cout << "Philosopher ID (0 to " << n - 1 << "): "; cin >> id;
            dp.stopEating(id);

        } else if (choice == 3) {
            dp.displayStatus();

        } else if (choice == 4) {
            cout << "Bye.\n";

        } else {
            cout << "Invalid.\n";
        }

    } while (choice != 4);
    return 0;
}





// #include <iostream>
// #include <vector>
// using namespace std;

// // ── Semaphore ────────────────────────────────────────────
// class Semaphore {
//     int value;
// public:
//     Semaphore(int v) : value(v) {}

//     bool wait() {
//         if (value > 0) { value--; return true; }
//         return false;
//     }
//     void signal()        { value++; }
//     int  getValue() const { return value; }
// };

// // ── DiningPhilosophers ───────────────────────────────────
// class DiningPhilosophers {
//     int              n;          // number of philosophers
//     vector<Semaphore> fork;      // one fork per philosopher
//     vector<bool>     eating;     // is philosopher eating?
//     Semaphore        room;       // allows only n-1 inside → prevents deadlock

// public:
//     DiningPhilosophers(int count) : n(count), room(count - 1) {
//         for (int i = 0; i < n; i++) {
//             fork.push_back(Semaphore(1));   // every fork is free
//             eating.push_back(false);
//         }
//     }

//     void startEating(int id) {
//         int left  = id - 1;          // left  fork index
//         int right = id % n;          // right fork index

//         // ── enter the room (at most n-1 philosophers inside) ──
//         if (!room.wait()) {
//             cout << "Philosopher " << id << " waiting outside room.\n";
//             return;
//         }

//         // ── pick up left fork ──
//         if (!fork[left].wait()) {
//             room.signal();
//             cout << "Philosopher " << id << " waiting for left fork.\n";
//             return;
//         }

//         // ── pick up right fork ──
//         if (!fork[right].wait()) {
//             fork[left].signal();
//             room.signal();
//             cout << "Philosopher " << id << " waiting for right fork.\n";
//             return;
//         }

//         // ── got both forks → eat ──
//         eating[id - 1] = true;
//         cout << "Philosopher " << id << " picked fork " << left + 1
//              << " and fork " << right + 1 << ".\n";
//         cout << "Philosopher " << id << " is eating.\n";
//     }

//     void stopEating(int id) {
//         int left  = id - 1;
//         int right = id % n;

//         if (!eating[id - 1]) {
//             cout << "Philosopher " << id << " is not eating.\n";
//             return;
//         }

//         // ── put down both forks ──
//         eating[id - 1] = false;
//         fork[left].signal();
//         fork[right].signal();
//         room.signal();

//         cout << "Philosopher " << id << " put down fork " << left + 1
//              << " and fork " << right + 1 << ".\n";
//         cout << "Philosopher " << id << " is thinking.\n";
//     }

//     void displayStatus() const {
//         cout << "\n--- Status ---\n";
//         cout << "Room semaphore = " << room.getValue() << "\n";
//         for (int i = 0; i < n; i++)
//             cout << "Philosopher " << i + 1 << " : "
//                  << (eating[i] ? "Eating" : "Thinking") << "\n";
//         cout << "Forks : ";
//         for (int i = 0; i < n; i++)
//             cout << "F" << i + 1 << "=" << (fork[i].getValue() == 1 ? "Free" : "Used") << " ";
//         cout << "\n";
//     }
// };

// // ── main ─────────────────────────────────────────────────
// int main() {
//     int n, choice;

//     cout << "Dining Philosophers Problem\n";
//     cout << "---------------------------\n";
//     cout << "Enter number of philosophers: ";
//     cin >> n;

//     if (n < 2) { cout << "Need at least 2.\n"; return 0; }

//     DiningPhilosophers dp(n);

//     do {
//         cout << "\n1. Start Eating\n2. Stop Eating\n3. Status\n4. Exit\nChoice: ";
//         cin >> choice;

//         if (choice == 1) {
//             int id; cout << "Philosopher ID: "; cin >> id;
//             dp.startEating(id);

//         } else if (choice == 2) {
//             int id; cout << "Philosopher ID: "; cin >> id;
//             dp.stopEating(id);

//         } else if (choice == 3) {
//             dp.displayStatus();

//         } else if (choice == 4) {
//             cout << "Bye.\n";

//         } else {
//             cout << "Invalid.\n";
//         }

//     } while (choice != 4);
//     return 0;
// }