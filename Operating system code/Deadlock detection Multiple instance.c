#include <stdio.h>

int main() {
    int processes, resources;

    printf("Enter the number of processes: ");
    scanf("%d", &processes);
    printf("Enter the number of resource types: ");
    scanf("%d", &resources);

    int alloc[10][10];
    int max_demand[10][10];
    int avail[10];
    int work[10];
    int finish[10];

    for (int i = 0; i < processes; i++) {
        finish[i] = 0;
    }

    printf("Enter the allocation matrix:\n");
    for (int i = 0; i < processes; i++) {
        for (int j = 0; j < resources; j++) {
            scanf("%d", &alloc[i][j]);
        }
    }

    printf("Enter the maximum demand matrix:\n");
    for (int i = 0; i < processes; i++) {
        for (int j = 0; j < resources; j++) {
            scanf("%d", &max_demand[i][j]);
        }
    }

    printf("Enter the available resources:\n");
    for (int i = 0; i < resources; i++) {
        scanf("%d", &avail[i]);
    }

    for (int i = 0; i < resources; i++) {
        work[i] = avail[i];
    }

    int deadlock = 0;
    int safe_sequence[processes];
    int count = 0;

    int processes_in_deadlock[processes];
    int num_processes_in_deadlock = 0;

    while (count < processes) {
        int found = 0;

        for (int i = 0; i < processes; i++) {
            if (!finish[i]) {
                int can_allocate = 1;

                for (int j = 0; j < resources; j++) {
                    if (max_demand[i][j] - alloc[i][j] > work[j]) {
                        can_allocate = 0;
                        break;
                    }
                }

                if (can_allocate) {
                    for (int j = 0; j < resources; j++) {
                        work[j] += alloc[i][j];
                    }

                    finish[i] = 1;
                    safe_sequence[count] = i;
                    count++;
                    found = 1;
                }
            }
        }

        if (!found) {

            processes_in_deadlock[num_processes_in_deadlock] = count;
            num_processes_in_deadlock++;
            deadlock = 1;
            break;
        }
    }

    if (deadlock) {
        printf("Deadlock detected.\n");
        printf("Processes in deadlock: ");
        for (int i = 0; i < num_processes_in_deadlock; i++) {
            printf("%d ", processes_in_deadlock[i]);
        }
        printf("\n");
    } else {
        printf("No deadlock detected.\n");
        printf("Safe sequence: ");
        for (int i = 0; i < processes; i++) {
            printf("%d ", safe_sequence[i]);
        }
        printf("\n");
    }

    return 0;
}

