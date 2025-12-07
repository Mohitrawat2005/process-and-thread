#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "scheduler.h"

/* Utility: copy array of processes */
static void copy_processes(Process dst[], Process src[], int n) {
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
        dst[i].remaining_time = src[i].burst_time;
        dst[i].completion_time = 0;
        dst[i].waiting_time = 0;
        dst[i].turnaround_time = 0;
    }
}

/* Utility: print results */
static void print_results(Process p[], int n) {
    double total_wt = 0;
    double total_tat = 0;
    printf("PID\tArrival\tBurst\tCompletion\tTurnaround\tWaiting\n");
    for (int i = 0; i < n; ++i) {
        printf("%d\t%d\t%d\t%d\t\t%d\t\t%d\n",
               p[i].pid, p[i].arrival_time, p[i].burst_time,
               p[i].completion_time, p[i].turnaround_time, p[i].waiting_time);
        total_wt += p[i].waiting_time;
        total_tat += p[i].turnaround_time;
    }
    printf("Average waiting time = %.2f\n", total_wt / n);
    printf("Average turnaround time = %.2f\n", total_tat / n);
}

/* FCFS: sort by arrival_time then compute */
void fcfs(Process p[], int n) {
    Process a[MAX_PROCS];
    copy_processes(a, p, n);

    /* sort by arrival time (stable) */
    for (int i = 0; i < n-1; ++i) {
        for (int j = i+1; j < n; ++j) {
            if (a[i].arrival_time > a[j].arrival_time) {
                Process t = a[i]; a[i] = a[j]; a[j] = t;
            }
        }
    }

    int current_time = 0;
    for (int i = 0; i < n; ++i) {
        if (current_time < a[i].arrival_time) {
            current_time = a[i].arrival_time; // CPU idle until arrival
        }
        a[i].completion_time = current_time + a[i].burst_time;
        a[i].turnaround_time = a[i].completion_time - a[i].arrival_time;
        a[i].waiting_time = a[i].turnaround_time - a[i].burst_time;
        current_time = a[i].completion_time;
    }

    print_results(a, n);
}

/* Non-preemptive SJF */
void sjf(Process p[], int n) {
    Process a[MAX_PROCS];
    copy_processes(a, p, n);

    int completed = 0;
    int current_time = 0;
    int visited[MAX_PROCS];
    memset(visited, 0, sizeof(visited));

    while (completed < n) {
        /* find the shortest job among arrived and not visited */
        int idx = -1;
        int min_burst = 1<<30;
        for (int i = 0; i < n; ++i) {
            if (!visited[i] && a[i].arrival_time <= current_time) {
                if (a[i].burst_time < min_burst) {
                    min_burst = a[i].burst_time;
                    idx = i;
                }
            }
        }
        if (idx == -1) {
            /* no process has arrived yet; advance time to next arrival */
            int next_arrival = 1<<30;
            for (int i = 0; i < n; ++i) {
                if (!visited[i] && a[i].arrival_time < next_arrival) {
                    next_arrival = a[i].arrival_time;
                }
            }
            current_time = next_arrival;
            continue;
        }

        /* execute chosen process */
        if (current_time < a[idx].arrival_time) current_time = a[idx].arrival_time;
        a[idx].completion_time = current_time + a[idx].burst_time;
        a[idx].turnaround_time = a[idx].completion_time - a[idx].arrival_time;
        a[idx].waiting_time = a[idx].turnaround_time - a[idx].burst_time;
        current_time = a[idx].completion_time;
        visited[idx] = 1;
        completed++;
    }

    /* print in pid order for clarity (optional) - here we print as completed order */
    print_results(a, n);
}

/* Non-preemptive Priority Scheduling (lower number -> higher priority) */
void priorityScheduling(Process p[], int n) {
    Process a[MAX_PROCS];
    copy_processes(a, p, n);

    int completed = 0;
    int current_time = 0;
    int visited[MAX_PROCS];
    memset(visited, 0, sizeof(visited));

    while (completed < n) {
        int idx = -1;
        int best_priority = 1<<30;
        for (int i = 0; i < n; ++i) {
            if (!visited[i] && a[i].arrival_time <= current_time) {
                if (a[i].priority < best_priority) {
                    best_priority = a[i].priority;
                    idx = i;
                }
            }
        }
        if (idx == -1) {
            int next_arrival = 1<<30;
            for (int i = 0; i < n; ++i) {
                if (!visited[i] && a[i].arrival_time < next_arrival) {
                    next_arrival = a[i].arrival_time;
                }
            }
            current_time = next_arrival;
            continue;
        }

        if (current_time < a[idx].arrival_time) current_time = a[idx].arrival_time;
        a[idx].completion_time = current_time + a[idx].burst_time;
        a[idx].turnaround_time = a[idx].completion_time - a[idx].arrival_time;
        a[idx].waiting_time = a[idx].turnaround_time - a[idx].burst_time;
        current_time = a[idx].completion_time;
        visited[idx] = 1;
        completed++;
    }

    print_results(a, n);
}

/* Round Robin */
void roundRobin(Process p[], int n, int quantum) {
    if (quantum <= 0) {
        printf("Invalid quantum. Must be > 0\n");
        return;
    }

    Process a[MAX_PROCS];
    copy_processes(a, p, n);

    int time = 0;
    int remaining = n;
    int completed = 0;
    int queue[MAX_PROCS*10];
    int qfront = 0, qrear = 0;
    int inqueue[MAX_PROCS];
    memset(inqueue, 0, sizeof(inqueue));

    /* enqueue processes as they arrive; start from earliest arrival */
    int next_to_arrive = 0;
    /* sort by arrival temporarily to know arrival order */
    for (int i = 0; i < n-1; ++i)
        for (int j = i+1; j < n; ++j)
            if (a[i].arrival_time > a[j].arrival_time) { Process t = a[i]; a[i] = a[j]; a[j] = t; }

    /* we will keep a mapping to original PIDs if needed; but here PID is already present */
    /* enqueue all that have arrival_time == earliest arrival */
    if (n > 0) time = a[0].arrival_time;
    // enqueue all arrived at time
    for (int i = 0; i < n; ++i) {
        if (a[i].arrival_time <= time && !inqueue[i]) {
            queue[qrear++] = i;
            inqueue[i] = 1;
            next_to_arrive = i + 1;
        }
    }

    while (qfront < qrear) {
        int idx = queue[qfront++];

        /* if nothing left (shouldn't happen), break */
        if (a[idx].remaining_time <= 0) continue;

        int exec = (a[idx].remaining_time <= quantum) ? a[idx].remaining_time : quantum;
        a[idx].remaining_time -= exec;
        time += exec;

        /* add newly arrived processes to queue */
        for (int i = next_to_arrive; i < n; ++i) {
            if (!inqueue[i] && a[i].arrival_time <= time) {
                queue[qrear++] = i;
                inqueue[i] = 1;
                next_to_arrive = i + 1;
            }
        }

        if (a[idx].remaining_time > 0) {
            /* requeue */
            queue[qrear++] = idx;
        } else {
            /* completed */
            a[idx].completion_time = time;
            a[idx].turnaround_time = a[idx].completion_time - a[idx].arrival_time;
            a[idx].waiting_time = a[idx].turnaround_time - a[idx].burst_time;
            completed++;
        }

        /* If queue empty but some processes still not arrived, advance time to next arrival and enqueue it */
        if (qfront >= qrear && completed < n) {
            int next_arr = 1<<30;
            for (int i = 0; i < n; ++i) {
                if (a[i].remaining_time > 0 && a[i].arrival_time < next_arr && !inqueue[i]) {
                    next_arr = a[i].arrival_time;
                }
            }
            if (next_arr != (1<<30)) {
                time = (time < next_arr) ? next_arr : time;
                for (int i = 0; i < n; ++i) {
                    if (!inqueue[i] && a[i].arrival_time <= time) {
                        queue[qrear++] = i;
                        inqueue[i] = 1;
                    }
                }
            }
        }
    }

    /* print results */
    /* The array 'a' was sorted by arrival for queueing; let's print by PID order or current array order */
    print_results(a, n);
}
