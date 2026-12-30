#include <stdio.h>
#include <string.h>

#define N 4
#define Q 2

typedef struct {
    char id[4];
    int arrival, burst, remaining;
    int completion, first_start;
} Process;

void print_metrics(Process p[]) {
    double avg_wait = 0, avg_tat = 0;
    printf("PID  CT  TAT  WT  RT\n");
    for (int i = 0; i < N; i++) {
        int tat = p[i].completion - p[i].arrival;
        int wt = tat - p[i].burst;
        int rt = p[i].first_start - p[i].arrival;
        avg_wait += wt;
        avg_tat += tat;
        printf("%-4s %2d  %3d  %2d  %2d\n", p[i].id,
               p[i].completion, tat, wt, rt);
    }
    printf("Average WT : %.2f\n", avg_wait / N);
    printf("Average TAT: %.2f\n", avg_tat / N);
}

void fcfs(Process input[]) {
    Process p[N]; memcpy(p, input, sizeof(p));
    int time = 0;
    printf("\nFCFS\nGantt: ");
    for (int i = 0; i < N; i++) {
        if (time < p[i].arrival) time = p[i].arrival;
        p[i].first_start = time;
        printf("%s[%d-%d] ", p[i].id, time, time + p[i].burst);
        time += p[i].burst;
        p[i].completion = time;
    }
    printf("\n");
    print_metrics(p);
}

void sjf(Process input[]) {
    Process p[N]; memcpy(p, input, sizeof(p));
    int time = 0, done = 0, used[N] = {0};
    printf("\nSJF (non-preemptive)\nGantt: ");
    while (done < N) {
        int best = -1;
        for (int i = 0; i < N; i++)
            if (!used[i] && p[i].arrival <= time &&
                (best == -1 || p[i].burst < p[best].burst)) best = i;
        if (best == -1) { time++; continue; }
        p[best].first_start = time;
        printf("%s[%d-%d] ", p[best].id, time, time + p[best].burst);
        time += p[best].burst;
        p[best].completion = time;
        used[best] = 1; done++;
    }
    printf("\n");
    print_metrics(p);
}

void round_robin(Process input[]) {
    Process p[N]; memcpy(p, input, sizeof(p));
    int time = 0, finished = 0, next = 0, queue[100], head = 0, tail = 0;
    int added[N] = {0};
    printf("\nRound Robin (q=%d)\nGantt: ", Q);
    while (finished < N) {
        for (int i = 0; i < N; i++)
            if (!added[i] && p[i].arrival <= time)
                queue[tail++] = i, added[i] = 1;
        if (head == tail) { time++; continue; }
        int i = queue[head++];
        if (p[i].first_start == -1) p[i].first_start = time;
        int run = p[i].remaining < Q ? p[i].remaining : Q;
        printf("%s[%d-%d] ", p[i].id, time, time + run);
        time += run; p[i].remaining -= run;
        for (int j = 0; j < N; j++)
            if (!added[j] && p[j].arrival <= time)
                queue[tail++] = j, added[j] = 1;
        if (p[i].remaining > 0) queue[tail++] = i;
        else p[i].completion = time, finished++;
    }
    printf("\n");
    print_metrics(p);
}

int main(void) {
    Process workload[N] = {
        {"P1", 0, 7, 7, 0, -1},
        {"P2", 1, 4, 4, 0, -1},
        {"P3", 2, 1, 1, 0, -1},
        {"P4", 3, 4, 4, 0, -1}
    };
    fcfs(workload);
    sjf(workload);
    round_robin(workload);
    return 0;
}
