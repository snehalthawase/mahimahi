// os phase 2
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cstdio>

#ifdef _WIN32
#include <conio.h>
#else
#define getch() getchar()
#endif

using namespace std;

// ============ FORWARD DECLARATIONS ============
void MOS();
void EXECUTE_USER_PROGRAM();
void GD();
void PD();
void H();
void LR();
void SR();
void CR();
void BT();
void simulation();
void Terminate(int msg);
void INIT();
void START_EXECUTION();
void Load();


// ============ GLOBAL VARIABLES ============
int flag = 0;
int currentLine;

char M[300][4];
char IR[4];
char R[4];
int IC;
int C;
int SI;

struct PCB {
    char JID[4];
    int TTL;
    int TLL;
};
struct PCB info;

int TTC;
int LLC;
int PI;
int TI;
int PTR;

int generated_no[100];
int generated_no_index;
int Program_card_couter;
int count = 0;

int key[30];
int value[30];
int key_index;

int gen_address;
int message;
char str[100];
int T;


// ============ EXECUTION LOG TABLE =============
#define MAX_LOG 500

struct LogEntry {
    int  step;
    char IR[5];
    int  IC;
    int  PI;
    int  TI;
    int  TTC;
    int  LLC;
    int  T;
    char R[5];
    char note[80];
};

struct LogEntry logTable[MAX_LOG];
int logCount = 0;

void addLog(const char* note) {
    if (logCount >= MAX_LOG) return;
    LogEntry *e = &logTable[logCount++];
    e->step = logCount;
    memcpy(e->IR, IR, 4); e->IR[4] = '\0';
    e->IC  = IC;
    e->PI  = PI;
    e->TI  = TI;
    e->TTC = TTC;
    e->LLC = LLC;
    e->T   = T;
    memcpy(e->R, R, 4); e->R[4] = '\0';
    strncpy(e->note, note, 79); e->note[79] = '\0';
}

void printLogTable() {
    printf("\n");
    printf("=======================================================================================================================\n");
    printf("                                      EXECUTION LOG TABLE                                                              \n");
    printf("=======================================================================================================================\n");
    printf("| %-4s | %-8s | %-4s | %-4s | %-4s | %-5s | %-5s | %-1s | %-8s | %-40s |\n",
           "Step", "IR", "IC", "PI", "TI", "TTC", "LLC", "T", "R", "Notes/Events");
    printf("-----------------------------------------------------------------------------------------------------------------------\n");
    for (int i = 0; i < logCount; i++) {
        LogEntry *e = &logTable[i];
        printf("| %-4d | %-8s | %-4d | %-4d | %-4d | %-5d | %-5d | %-1d | %-8s | %-40s |\n",
               e->step, e->IR, e->IC, e->PI, e->TI,
               e->TTC, e->LLC, e->T, e->R, e->note);
    }
    printf("=======================================================================================================================\n\n");
}


// Allocate function
int Allocate() {
    int address;
    int l = 0;
    while (1) {
        address = rand() % 30;
        for (int i = 0; i <= generated_no_index; i++) {
            if (generated_no[i] == address) { l = 1; break; }
        }
        if (l == 0) break;
        else l = 0;
    }
    generated_no_index++;
    generated_no[generated_no_index] = address;
    return address;
}

// print the memory block - all 300 rows
void print_memory_block() {
    printf("\n+-------+----------+\n");
    printf("| Addr  | Content  |\n");
    printf("+-------+----------+\n");
    for (int i = 0; i < 300; i++) {
        printf("| M[%3d]| %c%c%c%c     |\n",
               i, M[i][0], M[i][1], M[i][2], M[i][3]);
    }
    printf("+-------+----------+\n\n");
}

int Address_Map(int IC) {
    if (IC % 10 == 0 && IC != 0) count++;
    int address = (M[PTR + count][2] - '0') * 10 + (M[PTR + count][3] - '0');   //gives frame nuber
    address = address * 10 + IC % 10;
    return address;
}

int map(int add) {
    if (IR[0] == 'H' && IR[1] == ' ' && IR[2] == ' ' && IR[3] == ' ') return 0;
    if (IR[0] == 'B' && IR[1] == 'T') return 0;

    if (IR[2] - '0' < 0 || IR[2] - '0' > 9 || IR[3] - '0' < 0 || IR[3] - '0' > 9) {
        PI = 2;
        MOS();
        return 0;
    }

    for (int i = 0; i <= key_index; i++) {
        if (key[i] == (add / 10) * 10) {
            return (value[i]) * 10 + add % 10;
        }
    }

    PI = 3;
    MOS();
    return 0;
}

void Terminate(int msg) {
    T = 1;

    // --- write to output file ---
    ofstream fp("o2.txt", ios::app);
    fp << "\nJob ID: ";
    fp.write(info.JID, 4);
    fp << "\n";
    switch (msg) {
    case 0: fp << "  Job terminated normally no error\n"; break;
    case 1: fp << "  Data out of range\n";               break;
    case 2: fp << "  Line limit exceeded error\n";        break;
    case 3: fp << "  Time limit exceeded error\n";        break;
    case 4: fp << "  Invalid opcode error\n";             break;
    case 5: fp << "  Invalid operand error\n";            break;
    case 6: fp << "  Invalid page fault error\n";         break;
    case 7: fp << "  Time limit exceeded and invalid opcode\n";   break;
    case 8: fp << "  Time limit exceeded and invalid operand\n";  break;
    }
    fp << "IC is "  << IC       << "\n";
    fp << "IR has ";
    fp.write(IR, 4);
    fp << "\n";
    fp << "TTC is " << TTC      << "\n";
    fp << "TTL is " << info.TTL << "\n";
    fp << "LLC is " << LLC      << "\n";
    fp << "TLL is " << info.TLL << "\n\n";

    const char *msgs[] = {
        "HALT-Normal","HALT-OutOfData","HALT-LineLimitExc","HALT-TimeLimitExc",
        "HALT-BadOpcode","HALT-BadOperand","HALT-InvalidPageFault",
        "HALT-TLE+Opcode","HALT-TLE+Operand"
    };
    char note[80];
    snprintf(note, 80, "%s", (msg >= 0 && msg <= 8) ? msgs[msg] : "HALT-Unknown");
    addLog(note);
}

void GD() {
    int row = map((IR[2] - '0') * 10 + (IR[3] - '0'));
    int col = 0;

    
    FILE *fp = fopen("i2.txt", "r");
    fseek(fp, currentLine, SEEK_SET);
    fgets(str, 100, fp);

    if (str[0]=='$' && str[1]=='E' && str[2]=='N' && str[3]=='D') {
        message = 1;
        addLog("GD->OutOfData");
        Terminate(1);
        fclose(fp);
        return;
    }

    int len = (int)strlen(str);
    for (int i = 0; i < len - 1; i++) {
        M[row][col] = str[i];
        col++;
        if (col == 4) { row++; col = 0; }
    }
    currentLine = (int)ftell(fp);
    SI = 0;
    fclose(fp);
    addLog("GD->DataRead");
}

void PD() {
    LLC++;
    if (LLC > info.TLL) {
        addLog("PD->LineLimitExceeded");
        Terminate(2);
        return;
    }

    ofstream fp("o2.txt", ios::app);
    if (flag == 0) flag++;
    else fp << "\n";

    int row = map((IR[2] - '0') * 10 + (IR[3] - '0'));
    for (int i = row; i < row + 10; i++)
        for (int j = 0; j < 4; j++)
            fp << M[i][j];

    SI = 0;
    addLog("PD->OutputWritten");
}

void H() {
    addLog("H->NormalTerminate");
    Terminate(0);
}

void LR() {
    int row = map((IR[2] - '0') * 10 + (IR[3] - '0'));
    for (int i = 0; i < 4; i++) R[i] = M[row][i];
    char note[80];
    snprintf(note, 80, "LR: R<-M[%d]=%c%c%c%c",
             row, M[row][0], M[row][1], M[row][2], M[row][3]);
    addLog(note);
}

void SR() {
    int row = map((IR[2] - '0') * 10 + (IR[3] - '0'));
    for (int i = 0; i < 4; i++) M[row][i] = R[i];
    char note[80];
    snprintf(note, 80, "SR: M[%d]<-R=%c%c%c%c",
             row, R[0], R[1], R[2], R[3]);
    addLog(note);
}

void CR() {
    int row = map((IR[2] - '0') * 10 + (IR[3] - '0'));
    C = 1;
    for (int i = 0; i < 4; i++) {
        if (R[i] != M[row][i]) { C = 0; break; }
    }
    char note[80];
    snprintf(note, 80, "CR: C=%d", C);
    addLog(note);
}

void BT() {
    if (C == 1) {
        IC = (IR[2] - '0') * 10 + (IR[3] - '0');
        C = 0;
        char note[80];
        snprintf(note, 80, "BT: Branch taken->IC=%d", IC);
        addLog(note);
    } else {
        addLog("BT: Branch NOT taken");
    }
}

void MOS() {
    if (TI == 0) {
        if      (SI == 1) { GD(); }
        else if (SI == 2) { PD(); }
        else if (SI == 3) { H();  }
        else if (PI == 1) { addLog("PI=1 BadOpcode");  Terminate(4); }
        else if (PI == 2) { addLog("PI=2 BadOperand"); Terminate(5); }
        else if (PI == 3) {
            if ((IR[0]=='G' && IR[1]=='D') || (IR[0]=='S' && IR[1]=='R')) {
                key_index++;
                key[key_index]   = (IR[2] - '0') * 10 + (IR[3] - '0');
                value[key_index] = Allocate();
                int temp = value[key_index];
                M[PTR + Program_card_couter][0] = '1';
                M[PTR + Program_card_couter][3] = temp % 10 + '0';
                M[PTR + Program_card_couter][2] = temp / 10 + '0';
                Program_card_couter++;
                PI = 0;
                char note[80];
                snprintf(note, 80, "PageFault->Allocated frame %d for VA %d",
                         temp, key[key_index]);
                addLog(note);
            } else {
                addLog("PI=3 InvalidPageFault");
                Terminate(6);
            }
        }
    } else if (TI == 2) {
        if (PI == 0) {
            if (IR[0]=='P' && IR[1]=='D') PD();
            addLog("TI=2 TimeLimitExc");
            Terminate(3);
        }
        else if (PI == 1) { addLog("TI=2+PI=1"); Terminate(7); }
        else if (PI == 2) { addLog("TI=2+PI=2"); Terminate(8); }
        else if (PI == 3) { addLog("TI=2+PI=3"); Terminate(3); }
    }
}

void simulation() {
    TTC++;
    if (TTC > info.TTL) TI = 2;
}

void EXECUTE_USER_PROGRAM() {
    while (1) {
        int addr = Address_Map(IC);
        for (int i = 0; i < 4; i++) IR[i] = M[addr][i];
        IC++;

        simulation();

        gen_address = map((IR[2] - '0') * 10 + (IR[3] - '0'));

        if (T == 1) break;

        if (!((IR[0]=='G' && IR[1]=='D') || (IR[0]=='P' && IR[1]=='D') ||
              (IR[0]=='H' && IR[1]==' ') || (IR[0]=='L' && IR[1]=='R') ||
              (IR[0]=='S' && IR[1]=='R') || (IR[0]=='C' && IR[1]=='R') ||
              (IR[0]=='B' && IR[1]=='T'))) {
            PI = 1;
            MOS();
            break;
        }

        if      (TI == 2)                  { MOS(); break; }
        else if (IR[0]=='G' && IR[1]=='D') { SI=1; MOS(); if(T==1) break; }
        else if (IR[0]=='P' && IR[1]=='D') { SI=2; MOS(); if(T==1) break; }
        else if (IR[0]=='H' && IR[1]==' ') { SI=3; MOS(); break; }
        else if (IR[0]=='L' && IR[1]=='R') { LR(); }
        else if (IR[0]=='S' && IR[1]=='R') { SR(); }
        else if (IR[0]=='B' && IR[1]=='T') { BT(); }
        else if (IR[0]=='C' && IR[1]=='R') { CR(); }
    }
}

void START_EXECUTION() {
    IC = 0;
    EXECUTE_USER_PROGRAM();
}

void INIT() {
    for (int i = 0; i < 300; i++)
        for (int j = 0; j < 4; j++)
            M[i][j] = ' ';
    for (int i = 0; i < 4; i++) { IR[i] = ' '; R[i] = ' '; }
    IC = SI = C = T = currentLine = 0;
    info.TTL = info.TLL = TTC = LLC = PI = TI = message = 0;
    generated_no_index  = -1;
    Program_card_couter = 0;
    key_index = -1;
    count = 0;
    flag  = 0;
    logCount = 0;
}

void Load() {
    int jobNo = 0;

    
    FILE *fp = fopen("i2.txt", "r");
    if (!fp) { printf("i2.txt not found!\n"); exit(1); }

    while (fgets(str, 41, fp) != NULL) {

        // -------- $AMJ --------
        if (str[0]=='$' && str[1]=='A' && str[2]=='M' && str[3]=='J') {

            PTR = Allocate() * 10;
            info.JID[0]=str[4]; info.JID[1]=str[5];
            info.JID[2]=str[6]; info.JID[3]=str[7];
            info.TTL = (str[8]-'0')*1000  + (str[9]-'0')*100
                     + (str[10]-'0')*10   + (str[11]-'0');
            info.TLL = (str[12]-'0')*1000 + (str[13]-'0')*100
                     + (str[14]-'0')*10   + (str[15]-'0');

            for (int i = PTR; i < PTR + 10; i++) {
                M[i][0]='0'; M[i][2]='*'; M[i][3]='*';
            }

            printf("\n==========================================================\n");
            printf("  AMJ FOUND\n");
            printf("  JID  : %.4s\n", info.JID);
            printf("  TTL  : %d\n",   info.TTL);
            printf("  TLL  : %d\n",   info.TLL);
            printf("  PTR  : %d  (page table starts at M[%d])\n", PTR, PTR);
            printf("==========================================================\n");

            int col=0, temp, temp1;
            printf("\n  Loading program cards...\n");
            while (1) {
                fgets(str, 100, fp);
                if (str[0]=='$' && str[1]=='D' && str[2]=='T' && str[3]=='A') break;
                temp  = Allocate();
                temp1 = temp * 10;
                M[PTR + Program_card_couter][0] = '1';
                M[PTR + Program_card_couter][3] = temp % 10 + '0';
                M[PTR + Program_card_couter][2] = temp / 10 + '0';
                Program_card_couter++;
                col = 0;
                for (int i = 0; i < (int)strlen(str) - 1; i++) {
                    if (str[i] == ' ') break;
                    M[temp1][col] = str[i];
                    col++;
                    if (col == 4) { temp1++; col = 0; }
                }
                printf("  Program card loaded into frame %d (M[%d])\n", temp, temp*10);
            }
            currentLine = (int)ftell(fp);
            printf("\n  All program cards loaded. Data starts at file offset %d\n", currentLine);
            printf("\n  Press ENTER to start execution...\n");
            getch();
        }

        // -------- $DTA --------
        if (str[0]=='$' && str[1]=='D' && str[2]=='T' && str[3]=='A') {
            START_EXECUTION();
        }

        // -------- $END --------
        if (str[0]=='$' && str[1]=='E' && str[2]=='N' && str[3]=='D') {
            jobNo++;
            printf("\n\n========== JOB %.4s COMPLETED ===========\n", info.JID);
            printLogTable();
            printf("  Final Memory State (M[0] to M[299]):\n");
            print_memory_block();
            printf("\n  Check o2.txt for output.\n");
            printf("\n  Press ENTER to load next job...\n");
            getch();
            INIT();
        }
    }
    fclose(fp);
}

int main() {
    printf("\n===========================================================\n");
    printf("       MOS Phase 2 - Multiprogramming OS Simulator\n");
    printf("===========================================================\n");
    printf("  Input  file : i2.txt\n");
    printf("  Output file : o2.txt\n");
    printf("===========================================================\n\n");

    FILE *f = fopen("i2.txt", "r");
    if (!f) { printf("i2.txt not found!\n"); return 1; }
    char ch;
    printf("Contents of i2.txt:\n\n");
    while ((ch = (char)fgetc(f)) != EOF) printf("%c", ch);
    fclose(f);

    printf("\n\nPress ENTER to begin...\n");
    getch();

    srand((unsigned int)time(NULL));
    INIT();
    Load();
    return 0;
}