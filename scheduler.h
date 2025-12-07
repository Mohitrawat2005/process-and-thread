#ifndef SCHEDULER_H
#define SCHEDULER_H

#define MAX_PROCS 100

typedef struct {
    int pid;
    int arrival_time;
    int burst_time;
    int remaining_time;   // for RR
    int priority;
    int completion_time;
    int waiting_time;
    int turnaround_time;
} Process;

/* Scheduling algorithms */
void fcfs(Process p[], int n);
void sjf(Process p[], int n);                // non-preemptive SJF
void priorityScheduling(Process p[], int n); // non-preemptive priority (lower number = higher priority)
void roundRobin(Process p[], int n, int quantum);

#endif /* SCHEDULER_H */
