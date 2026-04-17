#include <stdio.h>

static int mark[20];

int main() {
    int alloc[10][10], request[10][10], avail[10], r[10], w[10];
    int processes, resources;

    printf("\nEnter the number of processes: ");
    scanf("%d", &processes);
    printf("\nEnter the number of resource types: ");
    scanf("%d", &resources);

    for (int i = 0; i < resources; i++) {
        printf("\nTotal Amount of the Resource R%d: ", i + 1);
        scanf("%d", &r[i]);
    }

    printf("\nEnter the request matrix:");
    for (int i = 0; i < processes; i++)
        for (int j = 0; j < resources; j++)
            scanf("%d", &request[i][j]);

    printf("\nEnter the allocation matrix:");
    for (int i = 0; i < processes; i++)
        for (int j = 0; j < resources; j++)
            scanf("%d", &alloc[i][j]);

    for (int j = 0; j < resources; j++) {
        avail[j] = r[j];
        for (int i = 0; i < processes; i++) {
            avail[j] -= alloc[i][j];
        }
    }

    for (int i = 0; i < processes; i++) {
        int count = 0;
        for (int j = 0; j < resources; j++) {
            if (alloc[i][j] == 0)
                count++;
            else
                break;
        }
        if (count == resources)
            mark[i] = 1;
    }

    for (int j = 0; j < resources; j++)
        w[j] = avail[j];

    for (int i = 0; i < processes; i++) {
        int canbeprocessed = 0;
        if (mark[i] != 1) {
            for (int j = 0; j < resources; j++) {
                if (request[i][j] <= w[j])
                    canbeprocessed = 1;
                else {
                    canbeprocessed = 0;
                    break;
                }
            }
            if (canbeprocessed) {
                mark[i] = 1;
                for (int j = 0; j < resources; j++)
                    w[j] += alloc[i][j];
            }
        }
    }

    int processes_in_deadlock[processes];
    int processes_not_in_deadlock[processes];
    int num_processes_in_deadlock = 0;
    int num_processes_not_in_deadlock = 0;

    for (int i = 0; i < processes; i++) {
        if (mark[i] != 1) {
            processes_in_deadlock[num_processes_in_deadlock] = i;
            num_processes_in_deadlock++;
        } else {
            processes_not_in_deadlock[num_processes_not_in_deadlock] = i;
            num_processes_not_in_deadlock++;
        }
    }

    if (num_processes_in_deadlock > 0) {
        printf("\n Deadlock detected.\n");
        printf("Processes in deadlock: ");
        for (int i = 0; i < num_processes_in_deadlock; i++)
            printf("%d ", processes_in_deadlock[i]);
        printf("\n");
    } else {
        printf("\n No Deadlock detected.\n");
        printf("Processes not in deadlock: ");
        for (int i = 0; i < num_processes_not_in_deadlock; i++)
            printf("%d ", processes_not_in_deadlock[i]);
        printf("\n");
    }

    return 0;
}
