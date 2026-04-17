#include <stdio.h>

int main() {
    int n, i, j;
    int avg_wt = 0, avg_tat = 0;

    printf("Enter the number of processes: ");
    scanf("%d", &n);

    int bt[n], rt[n], wt[n], tat[n];

    // Input burst times
    printf("Enter burst time:\n");
    for (i = 0; i < n; i++) {
        scanf("%d", &bt[i]);
        rt[i] = bt[i];
    }

    // Sort processes by burst time using Selection Sort
    for (i = 0; i < n - 1; i++) {
        int min_index = i;
        for (j = i + 1; j < n; j++) {
            if (rt[j] < rt[min_index]) {
                min_index = j;
            }
        }

        // Swap the processes
        int temp = rt[i];
        rt[i] = rt[min_index];
        rt[min_index] = temp;

        temp = bt[i];
        bt[i] = bt[min_index];
        bt[min_index] = temp;
    }

    // Calculate waiting time and turnaround time
    wt[0] = 0;
    tat[0] = bt[0];
    for (i = 1; i < n; i++) {
        wt[i] = wt[i - 1] + bt[i - 1];
        tat[i] = wt[i] + bt[i];
    }

    // Calculate average waiting time and average turnaround time
    for (i = 0; i < n; i++) {
        avg_wt += wt[i];
        avg_tat += tat[i];
    }

    avg_wt /= n;
    avg_tat /= n;

    printf("\nProcess\tBurst Time\tWaiting Time\tTurnaround Time\n");
    for (i = 0; i < n; i++) {
        printf("%d\t%d\t\t%d\t\t%d\n", i + 1, bt[i], wt[i], tat[i]);
    }

    printf("\nAverage Waiting Time: %d\n", avg_wt);
    printf("Average Turnaround Time: %d\n", avg_tat);

    return 0;
}

