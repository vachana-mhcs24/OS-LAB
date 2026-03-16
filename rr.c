#include <stdio.h>
#include <stdlib.h>

void sortByArrival(int n, int pid[], int at[], int bt[]) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (at[j] > at[j + 1]) {
                int temp;

                temp = at[j]; at[j] = at[j + 1]; at[j + 1] = temp;
                temp = bt[j]; bt[j] = bt[j + 1]; bt[j + 1] = temp;
                temp = pid[j]; pid[j] = pid[j + 1]; pid[j + 1] = temp;
            }
        }
    }
}

void calculateTimesRR(int n, int pid[], int at[], int bt[], int tq,
                      int ct[], int tat[], int wt[], int rt[],
                      int ganttPid[], int start[], int end[], int *ganttCount) {
    int remaining[n], inQueue[n], firstRun[n];
    int queue[100], front = 0, rear = 0;
    int time = 0, completed = 0;

    *ganttCount = 0; // initialize gantt chart counter

    for (int i = 0; i < n; i++) {
        remaining[i] = bt[i];
        ct[i] = 0; rt[i] = 0; inQueue[i] = 0; firstRun[i] = 0;
    }

    for (int i = 0; i < n; i++) {
        if (at[i] <= time) {
            queue[rear++] = i;
            inQueue[i] = 1;
        }
    }

    while (completed < n) {
        if (front == rear) {
            time++;
            for (int i = 0; i < n; i++) {
                if (!inQueue[i] && remaining[i] > 0 && at[i] <= time) {
                    queue[rear++] = i;
                    inQueue[i] = 1;
                }
            }
            continue;
        }

        int p = queue[front++];

        if (!firstRun[p]) {
            rt[p] = time - at[p];
            firstRun[p] = 1;
        }

        // Record start time
        start[*ganttCount] = time;
        ganttPid[*ganttCount] = pid[p];

        if (remaining[p] > tq) {
            time += tq;
            remaining[p] -= tq;

            end[*ganttCount] = time;
            (*ganttCount)++;

            for (int i = 0; i < n; i++) {
                if (!inQueue[i] && remaining[i] > 0 && at[i] <= time) {
                    queue[rear++] = i;
                    inQueue[i] = 1;
                }
            }

            queue[rear++] = p;
        } else {
            time += remaining[p];
            remaining[p] = 0;
            ct[p] = time;
            completed++;

            end[*ganttCount] = time;
            (*ganttCount)++;

            for (int i = 0; i < n; i++) {
                if (!inQueue[i] && remaining[i] > 0 && at[i] <= time) {
                    queue[rear++] = i;
                    inQueue[i] = 1;
                }
            }
        }
    }

    for (int i = 0; i < n; i++) {
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];
    }
}

void displayResults(int n, int pid[], int at[], int bt[],
                    int ct[], int tat[], int wt[], int rt[], int tq) {
    float totalTAT = 0, totalWT = 0, totalRT = 0;

    printf("\n=== Round Robin (TQ = %d) ===\n", tq);
    printf("\n%-5s %-5s %-5s %-5s %-5s %-5s %-5s\n",
           "PID", "AT", "BT", "CT", "TAT", "WT", "RT");
    printf("------------------------------------------------\n");

    for (int i = 0; i < n; i++) {
        printf("%-5d %-5d %-5d %-5d %-5d %-5d %-5d\n",
               pid[i], at[i], bt[i], ct[i], tat[i], wt[i], rt[i]);
        totalTAT += tat[i];
        totalWT += wt[i];
        totalRT += rt[i];
    }

    printf("\nAverage TAT = %.2f", totalTAT / n);
    printf("\nAverage WT  = %.2f", totalWT / n);
    printf("\nAverage RT  = %.2f\n", totalRT / n);
}

void displayGanttChart(int ganttPid[], int start[], int end[], int ganttCount) {
    printf("\n=== Gantt Chart ===\n");

    // Print process sequence
    for (int i = 0; i < ganttCount; i++) {
        printf("| P%d ", ganttPid[i]);
    }
    printf("|\n");

    // Print timeline
    printf("%d", start[0]);
    for (int i = 0; i < ganttCount; i++) {
        printf("    %d", end[i]);
    }
    printf("\n");
}

int main() {
    int n, tq;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    printf("Enter Time Quantum: ");
    scanf("%d", &tq);

    int *pid = (int *)malloc(n * sizeof(int));
    int *at  = (int *)malloc(n * sizeof(int));
    int *bt  = (int *)malloc(n * sizeof(int));
    int *ct  = (int *)malloc(n * sizeof(int));
    int *tat = (int *)malloc(n * sizeof(int));
    int *wt  = (int *)malloc(n * sizeof(int));
    int *rt  = (int *)malloc(n * sizeof(int));

    // Gantt chart arrays
    int ganttPid[100], start[100], end[100], ganttCount;

    for (int i = 0; i < n; i++) {
        pid[i] = i + 1;
        printf("\nProcess %d\n", pid[i]);
        printf("Arrival Time: ");
        scanf("%d", &at[i]);
        printf("Burst Time: ");
        scanf("%d", &bt[i]);
    }

    sortByArrival(n, pid, at, bt);
    calculateTimesRR(n, pid, at, bt, tq, ct, tat, wt, rt,
                     ganttPid, start, end, &ganttCount);
    displayResults(n, pid, at, bt, ct, tat, wt, rt, tq);
    displayGanttChart(ganttPid, start, end, ganttCount);

    free(pid); free(at); free(bt);
    free(ct); free(tat); free(wt); free(rt);

    return 0;
}
