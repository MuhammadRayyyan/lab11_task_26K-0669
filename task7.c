#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int day, month, year;
} Date;

typedef struct {
    char bookTitle[60];
    char memberID[10];
    Date checkoutTime;
    int returnDueDays;
    Date dueDate;
} Checkout;

int isLeap(int y) {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

int daysInMonth(int m, int y) {
    int days[] = {0,31,28,31,30,31,30,31,31,30,31,30,31};
    if (m == 2 && isLeap(y)) return 29;
    return days[m];
}

void calculateDueDate(Checkout *c) {
    c->dueDate = c->checkoutTime;
    int rem = c->returnDueDays;
    while (rem > 0) {
        c->dueDate.day++;
        if (c->dueDate.day > daysInMonth(c->dueDate.month, c->dueDate.year)) {
            c->dueDate.day = 1;
            c->dueDate.month++;
            if (c->dueDate.month > 12) {
                c->dueDate.month = 1;
                c->dueDate.year++;
            }
        }
        rem--;
    }
}

int dateToDays(Date d) {
    int total = d.year * 365 + d.day;
    for (int y = 0; y < d.year; y++) if (isLeap(y)) total++;
    for (int m = 1; m < d.month; m++) total += daysInMonth(m, d.year);
    return total;
}

int main() {
    Checkout *records = NULL;
    int count = 0, choice;

    do {
        printf("\n1. Checkout Book  2. Return Book  3. Overdue & Fines  4. Member Counts  5. Display All  0. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            char mID[10];
            printf("Member ID: "); scanf("%s", mID);
            int mCount = 0;
            for (int i = 0; i < count; i++) if (strcmp(records[i].memberID, mID) == 0) mCount++;
            if (mCount >= 3) {
                printf("Error: Member %s already has 3 books checked out.\n", mID);
                continue;
            }
            records = (Checkout *)realloc(records, (count + 1) * sizeof(Checkout));
            strcpy(records[count].memberID, mID);
            printf("Book Title: "); scanf(" %[^\n]", records[count].bookTitle);
            printf("Checkout Date (DD MM YYYY): ");
            scanf("%d %d %d", &records[count].checkoutTime.day, &records[count].checkoutTime.month, &records[count].checkoutTime.year);
            printf("Return Due Days: "); scanf("%d", &records[count].returnDueDays);
            calculateDueDate(&records[count]);
            count++;
        } else if (choice == 2) {
            char title[60];
            printf("Enter Book Title to return: "); scanf(" %[^\n]", title);
            int idx = -1;
            for (int i = 0; i < count; i++) if (strcmp(records[i].bookTitle, title) == 0) { idx = i; break; }
            if (idx == -1) { printf("Record not found.\n"); continue; }
            for (int i = idx; i < count - 1; i++) records[i] = records[i + 1];
            count--;
            records = (Checkout *)realloc(records, count * sizeof(Checkout));
            printf("Book returned and record removed.\n");
        } else if (choice == 3) {
            Date today;
            printf("Enter Today's Date (DD MM YYYY): ");
            scanf("%d %d %d", &today.day, &today.month, &today.year);
            int todayDays = dateToDays(today);
            printf("\n--- Overdue Books ---\n");
            for (int i = 0; i < count; i++) {
                int late = todayDays - dateToDays(records[i].dueDate);
                if (late > 0) {
                    printf("Book: %-25s | Member: %-8s | %d days late | Fine: Rs. %d\n",
                           records[i].bookTitle, records[i].memberID, late, late * 20);
                }
            }
        } else if (choice == 4) {
            for (int i = 0; i < count; i++) {
                int printed = 0;
                for (int j = 0; j < i; j++) if (strcmp(records[i].memberID, records[j].memberID) == 0) printed = 1;
                if (printed) continue;
                int c = 0;
                for (int j = 0; j < count; j++) if (strcmp(records[i].memberID, records[j].memberID) == 0) c++;
                printf("Member %-10s: %d book(s)\n", records[i].memberID, c);
            }
        } else if (choice == 5) {
            printf("\n%-25s %-10s %-12s %-12s\n", "Book Title", "MemberID", "Checkout", "Due Date");
            printf("----------------------------------------------------------------\n");
            for (int i = 0; i < count; i++) {
                printf("%-25s %-10s %02d/%02d/%04d   %02d/%02d/%04d\n",
                       records[i].bookTitle, records[i].memberID,
                       records[i].checkoutTime.day, records[i].checkoutTime.month, records[i].checkoutTime.year,
                       records[i].dueDate.day, records[i].dueDate.month, records[i].dueDate.year);
            }
        }
    } while (choice != 0);

    free(records);
    return 0;
}
