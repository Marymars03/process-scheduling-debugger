#ifdef _MSC_VER
#define _CRT_SECURE_NO_WARNINGS
#endif

#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

/* Use scanf_s on MSVC/Windows, standard scanf everywhere else */
#ifdef _MSC_VER
#define SCANF scanf_s
#else
#define SCANF scanf
#endif

#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"

#define READY      0
#define RUNNING    1
#define TERMINATED 2

#define MAX_PROCESSES 10

struct Process {
    int process_id;
    int arrival_time;
    int burst_time;
    int remaining_time;
    int state;
    int priority;
};

static int processA() { int count = 0; for (int i = 0; i < 10; i++) count++; return count; }
static int processB() { int count = 0; for (int i = 0; i < 15; i++) count++; return count; }
static int processC() { int count = 0; for (int i = 0; i < 20; i++) count++; return count; }
static int processD() { int count = 0; for (int i = 0; i < 25; i++) count++; return count; }
static int processE() { int count = 0; for (int i = 0; i < 30; i++) count++; return count; }
static int processF() { int count = 0; for (int i = 0; i < 35; i++) count++; return count; }
static int processG() { int count = 0; for (int i = 0; i < 40; i++) count++; return count; }
static int processH() { int count = 0; for (int i = 0; i < 45; i++) count++; return count; }
static int processI() { int count = 0; for (int i = 0; i < 50; i++) count++; return count; }
static int processJ() { int count = 0; for (int i = 0; i < 55; i++) count++; return count; }

/* FIX 3: Improved fixed-width column formatting to prevent drift */
static void printProcessState(struct Process proc[], int n, int time) {
    printf("\n%s========== Current Time: %d ==========%s\n", YELLOW, time, RESET);
    printf("%s---------------------------------------------------%s\n", BLUE, RESET);
    printf("| %-10s | %-14s | %-17s |\n", "Process ID", "Remaining Time", "State");
    printf("%s---------------------------------------------------%s\n", BLUE, RESET);

    for (int i = 0; i < n; i++) {
        const char* state_str = "UNKNOWN";
        const char* color = RESET;

        if (proc[i].state == READY) {
            state_str = "READY";
            color = GREEN;
        }
        else if (proc[i].state == RUNNING) {
            state_str = "RUNNING";
            color = YELLOW;
        }
        else if (proc[i].state == TERMINATED) {
            state_str = "TERMINATED";
            color = RED;
        }

        printf("| %-10d | %-14d | %s%-17s%s |\n",
            proc[i].process_id, proc[i].remaining_time,
            color, state_str, RESET);
    }
    printf("%s---------------------------------------------------%s\n\n", BLUE, RESET);
}

static void roundRobin(struct Process proc[], int n, int quantum) {
    int  time = 0;
    bool done = false;

    int earliest_arrival = 1000000;
    for (int i = 0; i < n; i++) {
        if (proc[i].arrival_time < earliest_arrival)
            earliest_arrival = proc[i].arrival_time;
    }
    time = earliest_arrival;

    /* FIX 4: flush any leftover newline before the first "Press Enter" prompt */
    int c;
    while ((c = getchar()) != '\n' && c != EOF);

    while (!done) {
        done = true;

        for (int i = 0; i < n; i++) {
            if (proc[i].arrival_time <= time && proc[i].remaining_time > 0) {
                done = false;

                if (proc[i].remaining_time > quantum) {
                    proc[i].state = RUNNING;
                    printProcessState(proc, n, time);
                    time += quantum;
                    proc[i].remaining_time -= quantum;
                }
                else {
                    proc[i].state = RUNNING;
                    printProcessState(proc, n, time);
                    time += proc[i].remaining_time;
                    proc[i].remaining_time = 0;
                    proc[i].state = TERMINATED;
                }

                printProcessState(proc, n, time);
                printf("Press Enter to proceed to the next step...\n");
                while (getchar() != '\n');

                if (proc[i].state != TERMINATED) {
                    proc[i].state = READY;
                }
                else {
                    printf("Process %d finished at time %d\n", proc[i].process_id, time);
                }
            }
        }

        if (done) {
            int min_arrival_time = -1;
            for (int i = 0; i < n; i++) {
                if (proc[i].arrival_time > time &&
                    (min_arrival_time == -1 || proc[i].arrival_time < min_arrival_time)) {
                    min_arrival_time = proc[i].arrival_time;
                }
            }
            if (min_arrival_time != -1) {
                time = min_arrival_time;
                done = false;
            }
        }
    }
}

static void fcfs(struct Process proc[], int n) {
    int time = 0;

    bool* processed = (bool*)malloc(n * sizeof(bool));
    if (processed == NULL) {
        printf("Memory allocation failed\n");
        return;
    }
    for (int i = 0; i < n; i++) processed[i] = false;

    for (int count = 0; count < n; count++) {
        int min_arrival_time = 1000000;
        int idx = -1;
        for (int i = 0; i < n; i++) {
            if (!processed[i] && proc[i].arrival_time < min_arrival_time) {
                min_arrival_time = proc[i].arrival_time;
                idx = i;
            }
        }

        if (idx != -1) {
            if (proc[idx].arrival_time > time)
                time = proc[idx].arrival_time;

            proc[idx].state = RUNNING;
            printProcessState(proc, n, time);
            printf("Process %d is running...\n", proc[idx].process_id);
            time += proc[idx].burst_time;
            proc[idx].remaining_time = 0;
            proc[idx].state = TERMINATED;
            printProcessState(proc, n, time);
            processed[idx] = true;
        }
    }
    free(processed);
}

static void sjf(struct Process proc[], int n) {
    int time = 0, completed = 0;
    while (completed < n) {
        int idx = -1, shortest = 1000000;
        for (int i = 0; i < n; i++) {
            if (proc[i].arrival_time <= time &&
                proc[i].state != TERMINATED &&
                proc[i].burst_time < shortest) {
                shortest = proc[i].burst_time;
                idx = i;
            }
        }
        if (idx != -1) {
            proc[idx].state = RUNNING;
            printProcessState(proc, n, time);
            printf("Process %d is running...\n", proc[idx].process_id);
            time += proc[idx].burst_time;
            proc[idx].remaining_time = 0;
            proc[idx].state = TERMINATED;
            printProcessState(proc, n, time);
            completed++;
        }
        else {
            time++;
        }
    }
}

static void srtf(struct Process proc[], int n) {
    int time = 0, completed = 0;
    int prev_idx = -1;
    while (completed < n) {
        int idx = -1, shortest = 1000000;
        for (int i = 0; i < n; i++) {
            if (proc[i].arrival_time <= time &&
                proc[i].state != TERMINATED &&
                proc[i].remaining_time < shortest) {
                shortest = proc[i].remaining_time;
                idx = i;
            }
        }
        if (idx != -1) {
            if (idx != prev_idx) {
                if (prev_idx != -1 && proc[prev_idx].state == RUNNING)
                    proc[prev_idx].state = READY;
                proc[idx].state = RUNNING;
                printProcessState(proc, n, time);
                printf("Process %d is running...\n", proc[idx].process_id);
                prev_idx = idx;
            }
            time++;
            proc[idx].remaining_time--;
            if (proc[idx].remaining_time == 0) {
                proc[idx].state = TERMINATED;
                printProcessState(proc, n, time);
                completed++;
                prev_idx = -1;
            }
        }
        else {
            time++;
        }
    }
}

static void priorityScheduling(struct Process proc[], int n) {
    int time = 0, completed = 0;
    int prev_idx = -1;

    while (completed < n) {
        int idx = -1, highest = -1;
        for (int i = 0; i < n; i++) {
            if (proc[i].arrival_time <= time &&
                proc[i].state != TERMINATED &&
                proc[i].priority > highest) {
                highest = proc[i].priority;
                idx = i;
            }
        }

        if (idx != -1) {
            if (idx != prev_idx) {
                if (prev_idx != -1 && proc[prev_idx].state == RUNNING)
                    proc[prev_idx].state = READY;
                proc[idx].state = RUNNING;
                printProcessState(proc, n, time);
                printf("Process %d is running...\n", proc[idx].process_id);
                prev_idx = idx;
            }
            time++;
            proc[idx].remaining_time--;
            if (proc[idx].remaining_time == 0) {
                proc[idx].state = TERMINATED;
                printProcessState(proc, n, time);
                completed++;
                prev_idx = -1;
            }
        }
        else {
            time++;
        }
    }
}

int main() {
    printf("%s====== Process Scheduling Debugger ======%s\n", BLUE, RESET);

    int num_processes, time_quantum;

    printf("\n%sEnter the number of processes (1-%d): %s", YELLOW, MAX_PROCESSES, RESET);
    /* FIX 1: replaced scanf_s with portable scanf */
    if (SCANF("%d", &num_processes) != 1) {
        printf("%sError reading the number of processes.%s\n", RED, RESET);
        return 1;
    }

    /* FIX 2: validate range to prevent infinite loop in selection below */
    if (num_processes < 1 || num_processes > MAX_PROCESSES) {
        printf("%sPlease enter a number between 1 and %d.%s\n", RED, MAX_PROCESSES, RESET);
        return 1;
    }

    while (getchar() != '\n');  /* flush newline */

    srand((unsigned int)time(NULL));

    int (*processes[MAX_PROCESSES])() = {
        processA, processB, processC, processD, processE,
        processF, processG, processH, processI, processJ
    };

    struct Process* proc = (struct Process*)malloc(num_processes * sizeof(struct Process));
    bool* selected = (bool*)calloc(MAX_PROCESSES, sizeof(bool));

    if (proc == NULL || selected == NULL) {
        printf("%sMemory allocation failed!%s\n", RED, RESET);
        free(proc);
        free(selected);
        return 1;
    }

    for (int i = 0; i < num_processes; i++) {
        int index;
        do {
            index = rand() % MAX_PROCESSES;
        } while (selected[index]);
        selected[index] = true;

        proc[i].process_id = index + 1;
        proc[i].burst_time = processes[index]();
        proc[i].arrival_time = rand() % 10;
        proc[i].remaining_time = proc[i].burst_time;
        proc[i].state = READY;
        proc[i].priority = rand() % 10 + 1;
    }

    printf("\n%s********** Initial Process Information ***************%s\n", GREEN, RESET);
    printf("%s-------------------------------------------------------%s\n", BLUE, RESET);
    printf("%-12s %-12s %-14s %-10s\n", "Process ID", "Burst Time", "Arrival Time", "Priority");
    printf("%s-------------------------------------------------------%s\n", BLUE, RESET);
    for (int i = 0; i < num_processes; i++) {
        printf("%-12d %-12d %-14d %-10d\n",
            proc[i].process_id, proc[i].burst_time,
            proc[i].arrival_time, proc[i].priority);
    }
    printf("%s-------------------------------------------------------%s\n", BLUE, RESET);

    int choice;
    printf("\n%sChoose Scheduling Type:%s\n1. Preemptive\n2. Non-Preemptive\n\n%sEnter choice: %s",
        YELLOW, RESET, YELLOW, RESET);
    /* FIX 1: replaced scanf_s with portable scanf throughout */
    if (SCANF("%d", &choice) != 1) {
        printf("%sError reading choice.%s\n", RED, RESET);
        free(proc); free(selected);
        return 1;
    }

    switch (choice) {
    case 1:
        printf("\n%sChoose Preemptive Scheduling Algorithm:%s\n"
            "1. Round Robin\n2. Shortest Remaining Time First (SRTF)\n3. Priority Scheduling\n\n"
            "%sEnter choice: %s", YELLOW, RESET, YELLOW, RESET);
        if (SCANF("%d", &choice) != 1) {
            printf("%sError reading choice.%s\n", RED, RESET);
            free(proc); free(selected);
            return 1;
        }
        if (choice == 1) {
            printf("%sEnter the time quantum: %s", YELLOW, RESET);
            if (SCANF("%d", &time_quantum) != 1) {
                printf("%sError reading the time quantum.%s\n", RED, RESET);
                free(proc); free(selected);
                return 1;
            }
            roundRobin(proc, num_processes, time_quantum);
        }
        else if (choice == 2) {
            srtf(proc, num_processes);
        }
        else if (choice == 3) {
            priorityScheduling(proc, num_processes);
        }
        else {
            printf("%sInvalid choice.%s\n", RED, RESET);
        }
        break;

    case 2:
        printf("\n%sChoose Non-Preemptive Scheduling Algorithm:%s\n"
            "1. FCFS\n2. SJF\n\n%sEnter choice: %s",
            YELLOW, RESET, YELLOW, RESET);
        if (SCANF("%d", &choice) != 1) {
            printf("%sError reading choice.%s\n", RED, RESET);
            free(proc); free(selected);
            return 1;
        }
        if (choice == 1) {
            fcfs(proc, num_processes);
        }
        else if (choice == 2) {
            sjf(proc, num_processes);
        }
        else {
            printf("%sInvalid choice.%s\n", RED, RESET);
        }
        break;

    default:
        printf("%sInvalid choice.%s\n", RED, RESET);
        break;
    }

    free(proc);
    free(selected);
    return 0;
}