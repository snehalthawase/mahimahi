#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <vector>
using namespace std;


//  Trace record – one entry per instruction
struct TraceLine {
    int    ic;
    string ir;
    string r;
    int    c;
    string action;
};


//  OS / Virtual Machine
class OS {
private:
    char         Memory[100][4];
    char         R[4];
    char         IR[4];
    unsigned int IC;
    bool         C;
    int          SI;

    vector<TraceLine> history;  

    // ── helpers ──────────────────────────────
    int  opAddr();               
    string irStr();              
    string rStr();               
    void printTrace();
    void printMemory();
    void displayState();

    // ── MOS services ─────────────────────────
    void READ();
    void WRITE();
    void HALT();
    void MOS();

public:
    fstream inputfile;
    fstream outputfile;

    void INIT();
    void LOAD();
    void Start();
    void EXECUTE();
};


//  INIT – clear everything
void OS::INIT() {
    for (int i = 0; i < 100; i++)
        for (int j = 0; j < 4; j++)
            Memory[i][j] = ' ';

    for (int i = 0; i < 4; i++) {
        IR[i] = ' ';
        R[i]  = ' ';
    }

    C  = false;
    IC = 0;
    SI = 0;
    history.clear();
}


//  Decode the 2-digit operand address from IR
int OS::opAddr() {
    int tens  = (IR[2] >= '0' && IR[2] <= '9') ? (IR[2] - '0') : 0;
    int units = (IR[3] >= '0' && IR[3] <= '9') ? (IR[3] - '0') : 0;
    return tens * 10 + units;
}


//  IR as a 4-char printable string
string OS::irStr() {
    string s = "";
    for (int i = 0; i < 4; i++)
        s += (IR[i] == ' ' ? ' ' : IR[i]);
    return s;
}

//  R as a 4-char printable string
string OS::rStr() {
    bool empty = true;
    for (int i = 0; i < 4; i++)
        if (R[i] != ' ') { empty = false; break; }

    if (empty) return "____";

    string s = "";
    for (int i = 0; i < 4; i++)
        s += (R[i] == ' ' ? ' ' : R[i]);
    return s;
}


//  Print the virtual-machine trace table
void OS::printTrace() {
    cout << "============================================================\n";
    cout << "                 VIRTUAL MACHINE TRACE\n";
    cout << "============================================================\n";
    cout << left
         << setw(6)  << "IC"
         << setw(10) << "IR"
         << setw(10) << "R"
         << setw(4)  << "C"
         << "INSTRUCTION / ACTION\n";
    cout << "------------------------------------------------------------\n";

    for (const auto& line : history) {
        cout << left
             << setw(6)  << line.ic
             << setw(10) << line.ir
             << setw(10) << line.r
             << setw(4)  << line.c
             << line.action << "\n";
    }
}


//  Print the full 100-cell memory table
void OS::printMemory() {
    cout << "\n============ FINAL MEMORY ============\n";
    for (int i = 0; i < 100; i++) {
        
        string val = "";
        bool   hasContent = false;
        for (int j = 0; j < 4; j++) {
            val += (Memory[i][j] == ' ' ? ' ' : Memory[i][j]);
            if (Memory[i][j] != ' ') hasContent = true;
        }

        // Print M[i] – plain sequential index, no zero-padding (M[0], M[1], ...)
        cout << "M[" << i << "]";

        if (hasContent)
            cout << "\t" << val;

        cout << "\n";

        
        if (i % 10 == 9) cout << "\n";
    }
    cout << "======================================\n";
}

//  Display full state after every instruction
void OS::displayState() {
    cout << "\n\n";
    printTrace();
    printMemory();
    cout << "\nPress Enter to continue...";
    cin.get();
    cout << "\n";
}

//  LOAD – read input file, find $AMJ blocks
void OS::LOAD() {
    string line;
    while (getline(inputfile, line)) {
        
        if (!line.empty() && line.back() == '\r') line.pop_back();

        if (line.size() >= 4 && line.substr(0, 4) == "$AMJ") {
            INIT();

            int x = 0;   

         
            while (getline(inputfile, line)) {
                if (!line.empty() && line.back() == '\r') line.pop_back();
                if (line.size() >= 4 && line.substr(0, 4) == "$DTA") break;

                
                int k = 0;
                while ((k < (int)line.size() || k == 0) && x < 100) {
                    if (k >= (int)line.size()) break;
                    for (int j = 0; j < 4; j++) {
                        Memory[x][j] = (k < (int)line.size()) ? line[k++] : ' ';
                    }
                    x++;
                }
            }

            Start();
        }
    }
}

void OS::Start() {
    IC = 0;
    EXECUTE();
}

//  EXECUTE – fetch-decode-execute loop
void OS::EXECUTE() {
    while (true) {
        // ── FETCH ────────────────────────────
        for (int i = 0; i < 4; i++) IR[i] = Memory[IC][i];

        int  savedIC  = IC;
        IC++;                       
        int  loc      = opAddr();

        string instrStr  = irStr();
        string regStr    = rStr();
        string actionText = "";

        // ── DECODE & EXECUTE ─────────────────
        if (IR[0] == 'G' && IR[1] == 'D') {
            SI = 1;
            MOS();                  
            actionText = "GD (Read into M[" + to_string(loc) + "])";
            history.push_back({savedIC, instrStr, regStr, (int)C, actionText});
            displayState();          
        }

        
        else if (IR[0] == 'P' && IR[1] == 'D') {
            SI = 2;
            MOS();                   
            actionText = "PD (Write from M[" + to_string(loc) + "])";
            history.push_back({savedIC, instrStr, regStr, (int)C, actionText});
            displayState();
        }

        
        else if (IR[0] == 'H' && IR[1] == ' ') {
            actionText = "HALT";
            history.push_back({savedIC, instrStr, regStr, (int)C, actionText});

            
            cout << "\n\n";
            printTrace();
            printMemory();

            SI = 3;
            MOS();
            break;
        }

        
        else if (IR[0] == 'L' && IR[1] == 'R') {
            for (int j = 0; j < 4; j++) R[j] = Memory[loc][j];
            actionText = "LR (R <- M[" + to_string(loc) + "])";
            history.push_back({savedIC, instrStr, rStr(), (int)C, actionText});
            displayState();
        }

        
        else if (IR[0] == 'S' && IR[1] == 'R') {
            for (int j = 0; j < 4; j++) Memory[loc][j] = R[j];
            actionText = "SR (M[" + to_string(loc) + "] <- R)";
            history.push_back({savedIC, instrStr, regStr, (int)C, actionText});
            displayState();
        }

      
        else if (IR[0] == 'C' && IR[1] == 'R') {
            int match = 0;
            for (int j = 0; j < 4; j++)
                if (Memory[loc][j] == R[j]) match++;
            C = (match == 4);
            actionText = "CR (Compare R & M[" + to_string(loc) + "]) -> C=" + to_string((int)C);
            history.push_back({savedIC, instrStr, regStr, (int)C, actionText});
            displayState();
        }

        
        else if (IR[0] == 'B' && IR[1] == 'T') {
            if (C) {
                IC = loc;         
                C  = false;        
                actionText = "BT (Branch to " + to_string(loc) + ") -> TAKEN";
            } else {
                actionText = "BT (Branch to " + to_string(loc) + ") -> NOT TAKEN";
            }
            history.push_back({savedIC, instrStr, regStr, (int)C, actionText});
            displayState();
        }

       
        else {
            actionText = "UNKNOWN";
            history.push_back({savedIC, instrStr, regStr, (int)C, actionText});

            cout << "\n\n";
            printTrace();
            printMemory();
            break;
        }
    }
}

//  MOS – Master Operating System services
void OS::MOS() {
    switch (SI) {
        case 1: READ();  break;
        case 2: WRITE(); break;
        case 3: HALT();  break;
    }
}

// READ – load one data record from $DTA section into memory starting at loc
void OS::READ() {
    string data;
    while (getline(inputfile, data)) {
        if (!data.empty() && data.back() == '\r') data.pop_back();
        if (!data.empty() && data[0] == '$') continue;
        break;
    }

    int loc = opAddr();
    int k   = 0;
    for (int cell = 0; cell < 10 && loc + cell < 100; cell++) {
        for (int j = 0; j < 4; j++) {
            Memory[loc + cell][j] = (k < (int)data.size()) ? data[k++] : ' ';
        }
    }
}

// WRITE – output 10 memory cells starting at loc, trimming trailing spaces
void OS::WRITE() {
    int loc = opAddr();
    string output = "";

    for (int cell = 0; cell < 10 && loc + cell < 100; cell++) {
        for (int j = 0; j < 4; j++) {
            output += Memory[loc + cell][j];
        }
    }

    int end = output.size() - 1;
    while (end >= 0 && output[end] == ' ') end--;
    output = output.substr(0, end + 1);

    outputfile << output << "\n";
}


void OS::HALT() {
    outputfile << "\n--- HALT ---\n\n";
}


//  main
int main() {
    OS os;

    os.inputfile.open("input.txt",  ios::in);
    os.outputfile.open("output.txt", ios::out);

    if (!os.inputfile) {
        cerr << "ERROR: Cannot open input.txt\n";
        return 1;
    }
    if (!os.outputfile) {
        cerr << "ERROR: Cannot open output.txt\n";
        return 1;
    }

    os.LOAD();

    os.inputfile.close();
    os.outputfile.close();

    cout << "\nExecution complete. Check output.txt\n";
    return 0;
}