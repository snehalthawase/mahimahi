#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// ============================================================
//  MOS PHASE 2 — Multiprogramming OS Simulation
//  Group 9 B2
//  Prajwal Atram | Hitashri Patil | Nupur Shinde
//  Vishal Singh  | Sameer Meshram
// ============================================================

// ─── MEMORY & REGISTERS ─────────────────────────────────────
char M[300][4];   // Physical memory: 300 blocks x 4 chars
char IR[5];       // Instruction Register
char R[4];        // General Purpose Register
int  IC;          // Instruction Counter
int  C;           // Toggle/Compare flag
int  SI;          // Service Interrupt

// ─── PROCESS DATA STRUCTURE (PCB) ───────────────────────────
// COMPLETE PCB — all fields required for Phase 2
typedef enum {
    PROCESS_NEW,
    PROCESS_READY,
    PROCESS_RUNNING,
    PROCESS_WAITING,
    PROCESS_TERMINATED
} ProcessState;

struct PCB {
    // ── Job Identification ──
    char JID[5];            // Job ID (4 chars + null)
    int  PID;               // Process ID (sequential)

    // ── Limits ──
    int  TTL;               // Total Time Limit
    int  TLL;               // Total Line Limit

    // ── CPU State (saved on context switch / interrupt) ──
    int  saved_IC;          // Saved Instruction Counter
    char saved_IR[5];       // Saved Instruction Register
    char saved_R[4];        // Saved General Purpose Register
    int  saved_C;           // Saved Compare Toggle

    // ── Memory Management ──
    int  PTR;               // Page Table Register (base address in M)
    int  page_count;        // Number of pages allocated
    int  page_table[10];    // Page table: logical -> physical frame mapping

    // ── Accounting ──
    int  TTC;               // Total Time Counter (used so far)
    int  LLC;               // Line Limit Counter (lines printed so far)

    // ── Process State ──
    ProcessState state;     // Current process state
    int  SI;                // Service Interrupt for this process
    int  PI;                // Program Interrupt for this process
    int  TI;                // Timer Interrupt for this process
    int  terminate_code;    // Exit/error code
};

// ─── GLOBAL PROCESS TABLE ───────────────────────────────────
#define MAX_PROCESSES 20
struct PCB process_table[MAX_PROCESSES];
int    process_count = 0;      // Total processes loaded so far
int    current_process = -1;   // Index into process_table of running process

// ─── SHORTHAND POINTER to current PCB ───────────────────────
struct PCB *info = NULL;

// ─── OTHER GLOBALS ───────────────────────────────────────────
int  flag = 0;
int  currentLine;
int  TTC;
int  LLC;
int  PI;
int  TI;
int  PTR;

int  generated_number[100];
int  generated_no_index;
int  Program_card_counter;
int  count = 0;

int  key[30];
int  value[30];
int  key_index;

int  gen_address;
int  message;
char str[100];
int  T;

// ─── FORWARD DECLARATIONS ───────────────────────────────────
void MOS();
void INIT();
void Load();
void EXECUTE();
void EXECUTE_USER_PROGRAM();
void simulation();
void GD();
void PD();
void H();
void LR();
void SR();
void CR();
void BT();
void HALT(int msg);
int  Allocate();
int  Address_Map(int ic);
int  map(int add);

// ============================================================
//  DISPLAY FUNCTIONS  (tables & status)
// ============================================================

void print_separator(int width) {
    for (int i = 0; i < width; i++) printf("=");
    printf("\n");
}

void print_line(int width) {
    for (int i = 0; i < width; i++) printf("-");
    printf("\n");
}

// ── PCB Table ────────────────────────────────────────────────
void print_PCB(struct PCB *p) {
    print_separator(70);
    printf("  PROCESS CONTROL BLOCK (PCB)\n");
    print_separator(70);

    // State string
    const char *state_str[] = {"NEW","READY","RUNNING","WAITING","TERMINATED"};

    printf("  %-25s : %s\n",  "Job ID",          p->JID);
    printf("  %-25s : %d\n",  "PID",              p->PID);
    printf("  %-25s : %s\n",  "Process State",    state_str[p->state]);
    print_line(70);
    printf("  %-25s : %d\n",  "Time Limit (TTL)", p->TTL);
    printf("  %-25s : %d\n",  "Line Limit (TLL)", p->TLL);
    printf("  %-25s : %d\n",  "Time Used (TTC)",  p->TTC);
    printf("  %-25s : %d\n",  "Lines Used (LLC)", p->LLC);
    print_line(70);
    printf("  %-25s : %d\n",  "Instruction Counter (IC)", p->saved_IC);
    printf("  %-25s : %.4s\n","Instruction Reg (IR)",     p->saved_IR);
    printf("  %-25s : %.4s\n","General Reg (R)",          p->saved_R);
    printf("  %-25s : %d\n",  "Compare Toggle (C)",       p->saved_C);
    print_line(70);
    printf("  %-25s : %d\n",  "Page Table Reg (PTR)",     p->PTR);
    printf("  %-25s : %d\n",  "Pages Allocated",          p->page_count);
    print_line(70);
    printf("  %-25s : SI=%d  PI=%d  TI=%d\n",
           "Interrupts", p->SI, p->PI, p->TI);
    printf("  %-25s : %d\n",  "Terminate Code",           p->terminate_code);
    print_separator(70);
}

// ── Page Table ───────────────────────────────────────────────
void print_page_table(struct PCB *p) {
    print_separator(50);
    printf("  PAGE TABLE  (Job: %s | PTR: %d)\n", p->JID, p->PTR);
    print_separator(50);
    printf("  %-15s | %-15s | %-10s\n", "Logical Page", "Physical Frame", "Valid");
    print_line(50);
    for (int i = 0; i < 10; i++) {
        char valid = (M[p->PTR + i][0] == '1') ? 'Y' : 'N';
        int  frame = -1;
        if (valid == 'Y') {
            frame = (M[p->PTR + i][2] - '0') * 10 + (M[p->PTR + i][3] - '0');
        }
        if (valid == 'Y')
            printf("  %-15d | %-15d | %-10c\n", i, frame, valid);
        else
            printf("  %-15d | %-15s | %-10c\n", i, "---", valid);
    }
    print_separator(50);
}

// ── Process Table (all processes) ───────────────────────────
void print_process_table() {
    const char *state_str[] = {"NEW","READY","RUNNING","WAITING","TERMINATED"};
    print_separator(80);
    printf("  PROCESS TABLE  (Total: %d)\n", process_count);
    print_separator(80);
    printf("  %-5s %-8s %-12s %-6s %-6s %-6s %-6s %-10s\n",
           "PID","JID","State","TTL","TLL","TTC","LLC","Term Code");
    print_line(80);
    for (int i = 0; i < process_count; i++) {
        printf("  %-5d %-8s %-12s %-6d %-6d %-6d %-6d %-10d\n",
               process_table[i].PID,
               process_table[i].JID,
               state_str[process_table[i].state],
               process_table[i].TTL,
               process_table[i].TLL,
               process_table[i].TTC,
               process_table[i].LLC,
               process_table[i].terminate_code);
    }
    print_separator(80);
}

// ── Interrupt Status ─────────────────────────────────────────
void print_interrupt_status() {
    print_separator(50);
    printf("  INTERRUPT STATUS\n");
    print_separator(50);
    printf("  %-20s : %d  (%s)\n", "Service Interrupt (SI)", SI,
           SI==1?"GD (Get Data)":SI==2?"PD (Put Data)":SI==3?"H (Halt)":"None");
    printf("  %-20s : %d  (%s)\n", "Program Interrupt (PI)", PI,
           PI==1?"Invalid Opcode":PI==2?"Invalid Operand":PI==3?"Page Fault":"None");
    printf("  %-20s : %d  (%s)\n", "Timer Interrupt (TI)", TI,
           TI==2?"Time Limit Exceeded":"None");
    print_separator(50);
}

// ── Memory Block (compact) ───────────────────────────────────
void print_memory_block() {
    print_separator(40);
    printf("  PHYSICAL MEMORY DUMP\n");
    print_separator(40);
    for (int i = 0; i < 300; i++) {
        // only print non-blank rows
        int blank = 1;
        for (int j = 0; j < 4; j++) {
            if (M[i][j] != ' ') { blank = 0; break; }
        }
        if (!blank) {
            printf("  M[%03d]  |%c%c%c%c|\n",
                   i, M[i][0], M[i][1], M[i][2], M[i][3]);
        }
    }
    print_separator(40);
}

// ── Register State ───────────────────────────────────────────
void print_registers() {
    printf("  Registers  =>  IC: %-4d  IR: [%.4s]  R: [%.4s]  C: %d\n",
           IC, IR, R, C);
}

// ── Key-Value (virtual->physical) map ───────────────────────
void print_map() {
    print_separator(40);
    printf("  VIRTUAL -> PHYSICAL ADDRESS MAP\n");
    print_separator(40);
    printf("  %-15s | %-15s\n", "Virtual Page", "Physical Frame");
    print_line(40);
    for (int i = 0; i <= key_index; i++) {
        printf("  %-15d | %-15d\n", key[i], value[i]);
    }
    print_separator(40);
}

// ============================================================
//  SAVE / RESTORE CPU STATE INTO PCB
// ============================================================
void save_context(struct PCB *p) {
    p->saved_IC = IC;
    memcpy(p->saved_IR, IR, 4); p->saved_IR[4] = '\0';
    memcpy(p->saved_R,  R,  4);
    p->saved_C  = C;
    p->TTC      = TTC;
    p->LLC      = LLC;
    p->SI       = SI;
    p->PI       = PI;
    p->TI       = TI;
    p->PTR      = PTR;
    p->page_count = Program_card_counter;
    // snapshot page table
    for (int i = 0; i < 10; i++) {
        if (M[PTR + i][0] == '1')
            p->page_table[i] = (M[PTR+i][2]-'0')*10 + (M[PTR+i][3]-'0');
        else
            p->page_table[i] = -1;
    }
}

void restore_context(struct PCB *p) {
    IC  = p->saved_IC;
    memcpy(IR, p->saved_IR, 4);
    memcpy(R,  p->saved_R,  4);
    C   = p->saved_C;
    TTC = p->TTC;
    LLC = p->LLC;
    SI  = p->SI;
    PI  = p->PI;
    TI  = p->TI;
    PTR = p->PTR;
    Program_card_counter = p->page_count;
}

// ============================================================
//  ALLOCATE — random unique frame
// ============================================================
int Allocate() {
    int address, l = 0;
    while (1) {
        address = rand() % 30;
        for (int i = 0; i <= generated_no_index; i++) {
            if (generated_number[i] == address) { l = 1; break; }
        }
        if (l == 0) break;
        l = 0;
    }
    generated_no_index++;
    generated_number[generated_no_index] = address;
    return address;
}

// ============================================================
//  ADDRESS TRANSLATION
// ============================================================
int Address_Map(int ic) {
    if (ic % 10 == 0 && ic != 0) count++;
    int address = (M[PTR + count][2] - '0') * 10 + (M[PTR + count][3] - '0');
    address = address * 10 + ic % 10;
    return address;
}

int map(int add) {
    if (IR[0]=='H' && IR[1]==' ' && IR[2]==' ' && IR[3]==' ') return 0;
    if (IR[0]=='B' && IR[1]=='T') return 0;

    if (IR[2]-'0' < 0 || IR[2]-'0' > 9 || IR[3]-'0' < 0 || IR[3]-'0' > 9) {
        PI = 2;
        printf("\n  [INTERRUPT] PI=2 — Invalid Operand at IC=%d  IR=%.4s\n", IC, IR);
        print_interrupt_status();
        MOS();
        return 0;
    }

    for (int i = 0; i <= key_index; i++) {
        if (key[i] == (add / 10) * 10)
            return (value[i]) * 10 + add % 10;
    }

    // Page fault
    PI = 3;
    printf("\n  [INTERRUPT] PI=3 — Page Fault at IC=%d  VA=%d\n", IC, add);
    print_interrupt_status();
    MOS();
    return 0;
}

// ============================================================
//  HALT / TERMINATE
// ============================================================
void HALT(int msg) {
    T = 1;
    if (info) {
        info->state         = PROCESS_TERMINATED;
        info->terminate_code = msg;
        save_context(info);
    }

    FILE *fp = fopen("output_phase2.txt", "a");

    // ── error message strings ──
    const char *err[] = {
        "No Error",
        "Out of Data",
        "Line Limit Exceeded",
        "Time Limit Exceeded",
        "Operation Code Error",
        "Operand Error",
        "Invalid Page Fault",
        "Time Limit Exceeded + Opcode Error",
        "Time Limit Exceeded + Operand Error"
    };

    // ── Console output: nice table ──
    printf("\n");
    print_separator(60);
    printf("  JOB TERMINATION REPORT\n");
    print_separator(60);
    printf("  %-25s : %s\n",  "Job ID",        info ? info->JID : "?");
    printf("  %-25s : %s\n",  "Status",         err[msg]);
    printf("  %-25s : %d\n",  "Final IC",       IC);
    printf("  %-25s : %.4s\n","Final IR",       IR);
    printf("  %-25s : %d\n",  "Time Used",      TTC);
    printf("  %-25s : %d\n",  "Time Limit",     info ? info->TTL : 0);
    printf("  %-25s : %d\n",  "Lines Printed",  LLC);
    printf("  %-25s : %d\n",  "Line Limit",     info ? info->TLL : 0);
    print_separator(60);

    // ── File output ──
    if (fp) {
        fprintf(fp, "\n");
        fprintf(fp, "==============================\n");
        fprintf(fp, "Job ID : %s\n", info ? info->JID : "?");
        fprintf(fp, "Status : %s\n", err[msg]);
        fprintf(fp, "IC     : %d\n", IC);
        fprintf(fp, "IR     : %.4s\n", IR);
        fprintf(fp, "TTC    : %d  /  TTL : %d\n", TTC, info ? info->TTL : 0);
        fprintf(fp, "LLC    : %d  /  TLL : %d\n", LLC, info ? info->TLL : 0);
        fprintf(fp, "==============================\n");
        fclose(fp);
    }
}

// ============================================================
//  SIMULATION — timer tick
// ============================================================
void simulation() {
    TTC++;
    if (info) info->TTC = TTC;
    if (TTC > (info ? info->TTL : 0)) {
        if (TI != 2) {
            TI = 2;
            printf("\n  [INTERRUPT] TI=2 — Timer expired at TTC=%d (TTL=%d)\n",
                   TTC, info ? info->TTL : 0);
            print_interrupt_status();
        }
    }
}

// ============================================================
//  MOS — Master Operating System (interrupt handler)
// ============================================================
void MOS() {
    printf("\n  >>> MOS called  SI=%d  PI=%d  TI=%d\n", SI, PI, TI);

    if (TI == 0) {
        if (SI == 1) { GD(); }
        else if (SI == 2) { PD(); }
        else if (SI == 3) { H(); }
        else if (PI == 1) { HALT(4); }
        else if (PI == 2) { HALT(5); }
        else if (PI == 3) {
            // Page fault — allocate new frame on-demand
            if ((IR[0]=='G' && IR[1]=='D') || (IR[0]=='S' && IR[1]=='R')) {
                key_index++;
                key[key_index]   = (IR[2]-'0')*10 + (IR[3]-'0');
                value[key_index] = Allocate();
                int temp = value[key_index];

                M[PTR + Program_card_counter][0] = '1';
                M[PTR + Program_card_counter][3] = temp % 10 + '0';
                M[PTR + Program_card_counter][2] = temp / 10 + '0';
                Program_card_counter++;

                printf("  [PAGE FAULT HANDLED] VA=%d -> Frame=%d\n",
                       key[key_index], temp);
                print_page_table(info);

                if (info) info->page_count = Program_card_counter;
                PI = 0;
                // return new physical address * 10
                gen_address = temp * 10;
            } else {
                HALT(6);
            }
        }
    }
    else if (TI == 2) {
        if (PI == 0) {
            if (IR[0]=='P' && IR[1]=='D') { PD(); }
            else if (IR[0]=='H' && IR[1]==' ') { H(); return; }
            HALT(3);
        }
        else if (PI == 1) { HALT(7); }
        else if (PI == 2) { HALT(8); }
        else if (PI == 3) { HALT(3); }
    }
}

// ============================================================
//  I/O SERVICE ROUTINES
// ============================================================
void GD() {
    printf("  [SI=1] GD — reading data line\n");
    int row = map((IR[2]-'0')*10 + (IR[3]-'0'));
    int col = 0;

    FILE *fp = fopen("input_phase2.txt", "r");
    fseek(fp, currentLine, SEEK_SET);
    fgets(str, 100, fp);

    if (str[0]=='$' && str[1]=='E' && str[2]=='N' && str[3]=='D') {
        message = 1;
        HALT(1);
        fclose(fp);
        return;
    }
    for (int i = 0; i < (int)strlen(str)-1; i++) {
        M[row][col] = str[i];
        col++;
        if (col == 4) { row++; col = 0; }
    }
    currentLine = ftell(fp);
    fclose(fp);
    SI = 0;
    if (info) info->SI = 0;
}

void PD() {
    LLC++;
    if (info) info->LLC = LLC;
    if (LLC > (info ? info->TLL : 9999)) {
        HALT(2);
        return;
    }
    printf("  [SI=2] PD — printing output line %d\n", LLC);

    FILE *fp = fopen("output_phase2.txt", "a");
    if (flag == 0) flag++;
    else fprintf(fp, "\n");

    int row = map((IR[2]-'0')*10 + (IR[3]-'0'));
    for (int i = row; i < row + 10; i++) {
        for (int j = 0; j < 4; j++) fputc(M[i][j], fp);
    }
    fclose(fp);
    SI = 0;
    if (info) info->SI = 0;
}

void H() {
    printf("  [SI=3] H — program halted normally\n");
    HALT(0);
}

// ============================================================
//  CPU INSTRUCTIONS
// ============================================================
void LR() {
    int row = map((IR[2]-'0')*10 + (IR[3]-'0'));
    for (int i = 0; i < 4; i++) R[i] = M[row][i];
    printf("  [LR] Load R <- M[%d]  R=%.4s\n", row, R);
}

void SR() {
    int row = map((IR[2]-'0')*10 + (IR[3]-'0'));
    for (int i = 0; i < 4; i++) M[row][i] = R[i];
    printf("  [SR] Store M[%d] <- R  R=%.4s\n", row, R);
}

void BT() {
    if (C == 1) {
        IC = (IR[2]-'0')*10 + (IR[3]-'0');
        C  = 0;
        printf("  [BT] Branch taken -> IC=%d\n", IC);
    }
}

void CR() {
    int row = map((IR[2]-'0')*10 + (IR[3]-'0'));
    C = 1;
    for (int i = 0; i < 4; i++) {
        if (R[i] != M[row][i]) { C = 0; break; }
    }
    printf("  [CR] Compare R vs M[%d] -> C=%d\n", row, C);
}

// ============================================================
//  EXECUTE
// ============================================================
void EXECUTE() {
    IC = 0;
    count = 0;
    EXECUTE_USER_PROGRAM();
}

void EXECUTE_USER_PROGRAM() {
    printf("\n");
    print_separator(60);
    printf("  STARTING EXECUTION  (Job: %s)\n", info ? info->JID : "?");
    print_separator(60);
    if (info) info->state = PROCESS_RUNNING;

    while (1) {
        int addr = Address_Map(IC);
        for (int i = 0; i < 4; i++) IR[i] = M[addr][i];
        IC++;

        printf("  IC=%-4d  addr=%-4d  IR=%.4s  ", IC-1, addr, IR);
        print_registers();

        simulation();
        gen_address = map((IR[2]-'0')*10 + (IR[3]-'0'));

        if (T == 1) break;

        // Opcode validation
        if (!((IR[0]=='G' && IR[1]=='D') ||
              (IR[0]=='P' && IR[1]=='D') ||
              (IR[0]=='H' && IR[1]==' ') ||
              (IR[0]=='L' && IR[1]=='R') ||
              (IR[0]=='S' && IR[1]=='R') ||
              (IR[0]=='C' && IR[1]=='R') ||
              (IR[0]=='B' && IR[1]=='T'))) {
            PI = 1;
            printf("\n  [INTERRUPT] PI=1 — Invalid Opcode [%.4s] at IC=%d\n", IR, IC);
            print_interrupt_status();
            MOS();
            break;
        }

        if (TI == 2) { MOS(); break; }

        if      (IR[0]=='G' && IR[1]=='D') { SI=1; MOS(); if(T==1) break; }
        else if (IR[0]=='P' && IR[1]=='D') { SI=2; MOS(); if(T==1) break; }
        else if (IR[0]=='H' && IR[1]==' ') { SI=3; MOS(); break; }
        else if (IR[0]=='L' && IR[1]=='R') { LR(); }
        else if (IR[0]=='S' && IR[1]=='R') { SR(); }
        else if (IR[0]=='B' && IR[1]=='T') { BT(); }
        else if (IR[0]=='C' && IR[1]=='R') { CR(); }
    }

    // Save final context into PCB
    if (info) save_context(info);
}

// ============================================================
//  INIT — reset everything for next job
// ============================================================
void INIT() {
    for (int i = 0; i < 300; i++)
        for (int j = 0; j < 4; j++)
            M[i][j] = ' ';

    for (int i = 0; i < 4; i++) { IR[i]=' '; R[i]=' '; }
    IC=0; SI=0; C=0; T=0; currentLine=0;
    TTC=0; LLC=0; PI=0; TI=0; message=0;
    generated_no_index=-1;
    Program_card_counter=0;
    key_index=-1;
    count=0;
    info=NULL;
    flag=0;
}

// ============================================================
//  LOAD — read input file, build page tables, run jobs
// ============================================================
void Load() {
    int job_num = 0;
    FILE *fp = fopen("input_phase2.txt", "r");
    if (!fp) { printf("  ERROR: input_phase2.txt not found!\n"); return; }

    while (fgets(str, 41, fp) != NULL) {

        // ── $AMJ — new job ──────────────────────────────────
        if (str[0]=='$' && str[1]=='A' && str[2]=='M' && str[3]=='J') {

            // Allocate PCB slot
            if (process_count >= MAX_PROCESSES) {
                printf("  ERROR: process table full!\n");
                break;
            }
            info = &process_table[process_count];
            current_process = process_count;
            process_count++;

            // Initialize PCB
            memset(info, 0, sizeof(struct PCB));
            info->PID   = process_count;
            info->state = PROCESS_NEW;
            info->terminate_code = -1;
            for (int i = 0; i < 10; i++) info->page_table[i] = -1;

            // Read JID and limits
            info->JID[0]=str[4]; info->JID[1]=str[5];
            info->JID[2]=str[6]; info->JID[3]=str[7];
            info->JID[4]='\0';

            info->TTL = (str[8]-'0')*1000  + (str[9]-'0')*100
                      + (str[10]-'0')*10   + (str[11]-'0');
            info->TLL = (str[12]-'0')*1000 + (str[13]-'0')*100
                      + (str[14]-'0')*10   + (str[15]-'0');

            // Allocate page table frame
            srand((unsigned)time(NULL));
            PTR = Allocate() * 10;
            info->PTR = PTR;

            // Initialize page table entries as invalid
            for (int i = PTR; i < PTR + 10; i++) {
                M[i][0]='0'; M[i][1]=' '; M[i][2]='*'; M[i][3]='*';
            }

            info->state = PROCESS_READY;

            printf("\n");
            print_separator(70);
            printf("  NEW JOB LOADED\n");
            print_separator(70);
            printf("  %-20s : %s\n", "Job ID",     info->JID);
            printf("  %-20s : %d\n", "PID",        info->PID);
            printf("  %-20s : %d\n", "TTL",        info->TTL);
            printf("  %-20s : %d\n", "TLL",        info->TLL);
            printf("  %-20s : %d\n", "PTR",        info->PTR);
            print_separator(70);

            // Load program cards into frames
            int col=0, temp, temp1;
            while (1) {
                fgets(str, 100, fp);
                if (str[0]=='$' && str[1]=='D' && str[2]=='T' && str[3]=='A') break;

                temp  = Allocate();
                temp1 = temp * 10;

                M[PTR + Program_card_counter][0] = '1';
                M[PTR + Program_card_counter][3] = temp % 10 + '0';
                M[PTR + Program_card_counter][2] = temp / 10 + '0';
                Program_card_counter++;

                col = 0;
                for (int i = 0; i < (int)strlen(str)-1; i++) {
                    if (str[i]==' ') break;
                    M[temp1][col] = str[i];
                    col++;
                    if (col==4) { temp1++; col=0; }
                }
            }

            info->page_count = Program_card_counter;
            // update page_table snapshot
            for (int i = 0; i < 10; i++) {
                if (M[PTR+i][0]=='1')
                    info->page_table[i]=(M[PTR+i][2]-'0')*10+(M[PTR+i][3]-'0');
            }

            currentLine = ftell(fp);

            // Show page table after loading
            print_page_table(info);
        }

        // ── $DTA — begin execution ───────────────────────────
        if (str[0]=='$' && str[1]=='D' && str[2]=='T' && str[3]=='A') {
            TTC=0; LLC=0; PI=0; TI=0; SI=0; T=0; C=0;
            if (info) {
                info->TTC=0; info->LLC=0;
                info->SI=0; info->PI=0; info->TI=0;
            }
            EXECUTE();
        }

        // ── $END — job done ──────────────────────────────────
        if (str[0]=='$' && str[1]=='E' && str[2]=='N' && str[3]=='D') {
            job_num++;
            printf("\n");

            // Final PCB dump
            if (info) print_PCB(info);

            // Final page table
            if (info) print_page_table(info);

            // Memory dump
            print_memory_block();

            // Full process table
            print_process_table();

            printf("\n  Job %d ($%s) complete. Press ENTER for next...\n",
                   job_num, info ? info->JID : "?");
            getchar();

            if (message==1) fseek(fp, ftell(fp)+2, SEEK_SET);

            INIT();
        }
    }
    fclose(fp);
}

// ============================================================
//  MAIN
// ============================================================
int main() {
    printf("\n");
    print_separator(72);
    printf("  MOS PHASE 2 — Multiprogramming OS Simulation\n");
    print_separator(72);
    printf("  Prajwal Atram  |  Hitashri Patil  |  Nupur Shinde\n");
    printf("  Vishal Singh   |  Sameer Meshram\n");
    print_separator(72);
    printf("\n  Features:\n");
    printf("    [i]  Paging              — demand paging with page tables\n");
    printf("    [ii] Error Handling      — 8 error codes, full termination report\n");
    printf("    [iii]Interrupt Handling  — SI / PI / TI generation & servicing\n");
    printf("    [iv] Process Data Struct — complete PCB with state, CPU context,\n");
    printf("                               memory info, accounting, interrupts\n\n");
    print_separator(72);

    FILE *f = fopen("input_phase2.txt", "r");
    if (!f) { printf("\n  ERROR: input_phase2.txt not found!\n"); return 1; }
    fclose(f);

    printf("\n  Input file found. Press ENTER to start simulation...\n");
    getchar();

    INIT();
    Load();

    printf("\n  Simulation complete. Output written to output_phase2.txt\n");
    print_separator(72);
    return 0;
}