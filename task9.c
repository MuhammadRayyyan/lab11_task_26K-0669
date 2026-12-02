#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int gateID;
    int entries;
    int exits;
    int isOpen;
} Gate;

int getInside(Gate *gates, int n) {
    int in = 0;
    for (int i = 0; i < n; i++) in += (gates[i].entries - gates[i].exits);
    return in;
}

int main() {
    int n, maxCap, choice;
    printf("Enter initial number of gates: "); scanf("%d", &n);
    printf("Enter venue maximum capacity : "); scanf("%d", &maxCap);

    Gate *gates = (Gate *)malloc(n * sizeof(Gate));
    for (int i = 0; i < n; i++) {
        gates[i].gateID = i + 1;
        gates[i].entries = 0;
        gates[i].exits = 0;
        gates[i].isOpen = 1;
    }

    do {
        printf("\n1. Record Entry  2. Record Exit  3. Add Gate  4. Close Gate  5. Report  0. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            int id, num;
            printf("Gate ID & number of entries: "); scanf("%d %d", &id, &num);
            if (id < 1 || id > n) { printf("Invalid gate.\n"); continue; }
            if (!gates[id - 1].isOpen) { printf("Gate %d is closed!\n", id); continue; }
            int inside = getInside(gates, n);
            if (inside + num > maxCap) {
                printf("Rejected: Exceeds venue capacity (%d)!\n", maxCap);
                continue;
            }
            gates[id - 1].entries += num;
            inside += num;
            if (inside >= 0.9f * maxCap) {
                printf("WARNING: Venue reached >= 90%% capacity (%d/%d)!\n", inside, maxCap);
            }
        } else if (choice == 2) {
            int id, num;
            printf("Gate ID & number of exits: "); scanf("%d %d", &id, &num);
            if (id < 1 || id > n) { printf("Invalid gate.\n"); continue; }
            int inside = getInside(gates, n);
            if (num > inside) {
                printf("Rejected: Exits exceed people currently inside (%d).\n", inside);
                continue;
            }
            gates[id - 1].exits += num;
        } else if (choice == 3) {
            gates = (Gate *)realloc(gates, (n + 1) * sizeof(Gate));
            gates[n].gateID = n + 1;
            gates[n].entries = 0;
            gates[n].exits = 0;
            gates[n].isOpen = 1;
            n++;
            printf("Gate %d opened.\n", n);
        } else if (choice == 4) {
            int id;
            printf("Gate ID to close: "); scanf("%d", &id);
            if (id >= 1 && id <= n) {
                gates[id - 1].isOpen = 0;
                printf("Gate %d closed.\n", id);
            }
        } else if (choice == 5) {
            int totalEntries = 0, inside = getInside(gates, n);
            for (int i = 0; i < n; i++) totalEntries += gates[i].entries;

            Gate *sorted = (Gate *)malloc(n * sizeof(Gate));
            for (int i = 0; i < n; i++) sorted[i] = gates[i];
            for (int i = 0; i < n - 1; i++) {
                for (int j = 0; j < n - i - 1; j++) {
                    if (sorted[j].entries < sorted[j + 1].entries) {
                        Gate tmp = sorted[j]; sorted[j] = sorted[j + 1]; sorted[j + 1] = tmp;
                    }
                }
            }
            printf("\n--- Attendance Report (Sorted) ---\n");
            for (int i = 0; i < n; i++) {
                float pct = totalEntries > 0 ? (sorted[i].entries * 100.0f / totalEntries) : 0.0f;
                printf("Gate %d [%s] | Entries: %d (%.1f%%) | Exits: %d\n",
                       sorted[i].gateID, sorted[i].isOpen ? "OPEN" : "CLOSED",
                       sorted[i].entries, pct, sorted[i].exits);
            }
            printf("Total Attendees: %d | Currently Inside: %d / %d\n", totalEntries, inside, maxCap);
            if (n > 0) printf("Highest Attendance Gate: Gate %d (%d entries)\n", sorted[0].gateID, sorted[0].entries);
            free(sorted);
        }
    } while (choice != 0);

    free(gates);
    return 0;
}
