#include <stdio.h>
#include <stdlib.h>
#include "scheduler.h"

int main() {
    int n;
    printf("Enter number of processes: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid number of processes.\n");
        return 1;
    }

    Process p[n];
    for (int i = 0; i < n; ++i) {
        p[i].pid = i + 1;
        printf("Process %d arrival time: ", p[i].pid);
        scanf("%d", &p[i].arrival_time);
        printf("Process %d burst time: ", p[i].pid);
        scanf("%d", &p[i].burst_time);
        printf("Process %d priority (lower = higher): ", p[i].pid);
        scanf("%d", &p[i].priority);
        p[i].remaining_time = p[i].burst_time;
        p[i].completion_time = p[i].waiting_time = p[i].turnaround_time = 0;
    }

    int choice;
    printf("\nChoose scheduling algorithm:\n");
    printf("1. FCFS\n2. SJF (non-preemptive)\n3. Priority (non-preemptive)\n4. Round Robin\nEnter choice: ");
    scanf("%d", &choice);

    int quantum;
    switch (choice) {
        case 1:
            printf("\n--- FCFS ---\n");
            fcfs(p, n);
            break;
        case 2:
            printf("\n--- SJF (non-preemptive) ---\n");
            sjf(p, n);
            break;
        case 3:
            printf("\n--- Priority (non-preemptive) ---\n");
            priorityScheduling(p, n);
            break;
        case 4:
            printf("Enter quantum (time slice): ");
            scanf("%d", &quantum);
            printf("\n--- Round Robin (quantum=%d) ---\n", quantum);
            roundRobin(p, n, quantum);
            break;
        default:
            printf("Invalid choice\n");
    }

    return 0;
}
