#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

typedef struct {
    char customerName[50];
    char carType;
    int duration;
    char unit;
    float totalCost;
} Rental;

int main() {
    int fleetE = 3, fleetS = 2, fleetL = 1;
    Rental *rentals = NULL;
    int count = 0, choice;

    do {
        printf("\n1. Rent a Car  2. End-of-Day Summary & Invoices  0. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            char type, unit;
            int dur;
            printf("Car Type (E=Economy[%d], S=Sedan[%d], L=Luxury[%d]): ", fleetE, fleetS, fleetL);
            scanf(" %c", &type);
            type = toupper(type);

            if ((type == 'E' && fleetE <= 0) || (type == 'S' && fleetS <= 0) || (type == 'L' && fleetL <= 0)) {
                printf("Sorry, no cars of type %c available.\n", type);
                continue;
            }
            if (type != 'E' && type != 'S' && type != 'L') { printf("Invalid car type.\n"); continue; }

            rentals = (Rental *)realloc(rentals, (count + 1) * sizeof(Rental));
            Rental *r = &rentals[count];
            printf("Customer Name: "); scanf(" %[^\n]", r->customerName);
            r->carType = type;
            printf("Unit (H=Hours, D=Days): "); scanf(" %c", &unit);
            r->unit = toupper(unit);
            printf("Duration: "); scanf("%d", &dur);
            r->duration = dur;

            if (type == 'E') fleetE--;
            else if (type == 'S') fleetS--;
            else fleetL--;

            count++;
        } else if (choice == 2 && count > 0) {
            int totalHours = 0, maxHours = -1;
            Rental *longest = &rentals[0];
            float totalRev = 0, revE = 0, revS = 0, revL = 0;

            printf("\n========== CUSTOMER INVOICES ==========\n");
            for (int i = 0; i < count; i++) {
                Rental *p = rentals + i;
                int hrs = (p->unit == 'D') ? p->duration * 24 : p->duration;
                totalHours += hrs;
                if (hrs > maxHours) { maxHours = hrs; longest = p; }

                float rate = 0;
                if (p->carType == 'E') rate = (p->unit == 'H') ? 500.0f : 8000.0f;
                else if (p->carType == 'S') rate = (p->unit == 'H') ? 800.0f : 12000.0f;
                else rate = (p->unit == 'H') ? 1500.0f : 22000.0f;

                float base = rate * p->duration;
                float discRate = (hrs > 7 * 24) ? 0.10f : (hrs > 3 * 24) ? 0.05f : 0.0f;
                float discount = base * discRate;
                float afterDisc = base - discount;
                float tax = afterDisc * 0.16f;
                p->totalCost = afterDisc + tax;

                totalRev += p->totalCost;
                if (p->carType == 'E') revE += p->totalCost;
                else if (p->carType == 'S') revS += p->totalCost;
                else revL += p->totalCost;

                printf("Customer: %-18s | Car: %c | %d %c (%d hrs)\n", p->customerName, p->carType, p->duration, p->unit, hrs);
                printf("  Rate: Rs. %.2f | Disc: -Rs. %.2f | Tax(16%%): +Rs. %.2f | Total: Rs. %.2f\n",
                       rate, discount, tax, p->totalCost);
            }
            printf("\n========== DAILY SUMMARY ==========\n");
            printf("Total Rental Time : %d hours (Avg: %.2f hours)\n", totalHours, (float)totalHours / count);
            printf("Longest Rental    : %s (%d hours)\n", longest->customerName, maxHours);
            printf("Total Revenue     : Rs. %.2f\n", totalRev);
            printf("By Type -> Economy: Rs. %.2f | Sedan: Rs. %.2f | Luxury: Rs. %.2f\n", revE, revS, revL);
        }
    } while (choice != 0);

    free(rentals);
    return 0;
}
