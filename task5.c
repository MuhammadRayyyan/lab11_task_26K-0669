#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char *studentName;
    char rollNumber[15];
    char seatNumber[12];
    int hallNumber;
} Seat;

int isValidRoll(const char *roll) {
    int len = strlen(roll);
    if (len < 6 || len > 12) return 0;
    for (int i = 0; i < len; i++) {
        if (!isalnum(roll[i])) return 0;
    }
    return 1;
}

int strCaseCmp(const char *a, const char *b) {
    while (*a && *b) {
        int diff = tolower((unsigned char)*a) - tolower((unsigned char)*b);
        if (diff != 0) return diff;
        a++; b++;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

void sortAndAssignSeats(Seat *seats, int count, int hallCap) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (strCaseCmp(seats[j].rollNumber, seats[j + 1].rollNumber) > 0) {
                Seat temp = seats[j];
                seats[j] = seats[j + 1];
                seats[j + 1] = temp;
            }
        }
    }
    for (int i = 0; i < count; i++) {
        seats[i].hallNumber = (i / hallCap) + 1;
        int seatInHall = (i % hallCap) + 1;
        sprintf(seats[i].seatNumber, "H%d-S%02d", seats[i].hallNumber, seatInHall);
    }
}

void displayByHall(Seat *seats, int count, int hallCap) {
    if (count == 0) { printf("No students registered.\n"); return; }
    sortAndAssignSeats(seats, count, hallCap);
    int currentHall = 0;
    for (int i = 0; i < count; i++) {
        if (seats[i].hallNumber != currentHall) {
            currentHall = seats[i].hallNumber;
            printf("\n=== Exam Hall %d ===\n", currentHall);
        }
        printf("  Seat: %-8s | Roll: %-12s | Name: %s\n",
               seats[i].seatNumber, seats[i].rollNumber, seats[i].studentName);
    }
}

int main() {
    int hallCap, count = 0, choice;
    printf("Enter exam hall capacity: ");
    scanf("%d", &hallCap);

    Seat *seats = (Seat *)malloc(sizeof(Seat));
    if (!seats) return 1;

    do {
        printf("\n1. Add Student  2. Remove Student  3. Search Roll  4. Display Plan  0. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            char nameBuf[100], rollBuf[15];
            printf("Enter Roll Number: ");
            scanf("%s", rollBuf);
            if (!isValidRoll(rollBuf)) {
                printf("Invalid roll number (must be 6-12 alphanumeric chars).\n");
                continue;
            }
            int dup = 0;
            for (int i = 0; i < count; i++) {
                if (strCaseCmp(seats[i].rollNumber, rollBuf) == 0) { dup = 1; break; }
            }
            if (dup) { printf("Duplicate roll number rejected.\n"); continue; }

            printf("Enter Student Name: ");
            scanf(" %[^\n]", nameBuf);

            seats = (Seat *)realloc(seats, (count + 1) * sizeof(Seat));
            seats[count].studentName = (char *)malloc(strlen(nameBuf) + 1);
            strcpy(seats[count].studentName, nameBuf);
            strcpy(seats[count].rollNumber, rollBuf);
            count++;
            sortAndAssignSeats(seats, count, hallCap);
            printf("Student added and seats updated.\n");
        } else if (choice == 2) {
            char rollBuf[15];
            printf("Enter Roll Number to remove: ");
            scanf("%s", rollBuf);
            int found = -1;
            for (int i = 0; i < count; i++) {
                if (strCaseCmp(seats[i].rollNumber, rollBuf) == 0) { found = i; break; }
            }
            if (found == -1) { printf("Student not found.\n"); continue; }
            free(seats[found].studentName);
            for (int i = found; i < count - 1; i++) seats[i] = seats[i + 1];
            count--;
            if (count > 0) seats = (Seat *)realloc(seats, count * sizeof(Seat));
            sortAndAssignSeats(seats, count, hallCap);
            printf("Student removed and seats regenerated.\n");
        } else if (choice == 3) {
            char rollBuf[15];
            printf("Enter Roll Number to search: ");
            scanf("%s", rollBuf);
            int found = 0;
            for (int i = 0; i < count; i++) {
                if (strCaseCmp(seats[i].rollNumber, rollBuf) == 0) {
                    printf("Found -> %s | Seat: %s (Hall %d)\n",
                           seats[i].studentName, seats[i].seatNumber, seats[i].hallNumber);
                    found = 1;
                    break;
                }
            }
            if (!found) printf("Roll number not found.\n");
        } else if (choice == 4) {
            displayByHall(seats, count, hallCap);
        }
    } while (choice != 0);

    for (int i = 0; i < count; i++) free(seats[i].studentName);
    free(seats);
    return 0;
}
