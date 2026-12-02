#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    int month;
    int year;
} Date;

typedef struct {
    char medicineName[40];
    int quantityAvailable;
    float unitPrice;
    int reorderLevel;
    Date expiry;
} Medicine;

int strCaseEqual(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) return 0;
        a++; b++;
    }
    return *a == *b;
}

void displayInventory(Medicine *inv, int count) {
    printf("\n%-20s %-6s %-10s %-8s %-10s\n", "Medicine", "Qty", "Price", "Reorder", "Expiry");
    printf("-----------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-20s %-6d Rs.%-7.2f %-8d %02d/%04d\n",
               inv[i].medicineName, inv[i].quantityAvailable, inv[i].unitPrice,
               inv[i].reorderLevel, inv[i].expiry.month, inv[i].expiry.year);
    }
}

int main() {
    Medicine *inv = NULL;
    int count = 0, choice;

    do {
        printf("\n1. Add  2. Remove  3. Sell  4. Restock  5. Search  6. Alerts & Value  7. Expiry Check  0. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            char name[40];
            printf("Medicine Name: "); scanf(" %[^\n]", name);
            int dup = 0;
            for (int i = 0; i < count; i++) if (strCaseEqual(inv[i].medicineName, name)) { dup = 1; break; }
            if (dup) { printf("Duplicate medicine rejected.\n"); continue; }

            inv = (Medicine *)realloc(inv, (count + 1) * sizeof(Medicine));
            strcpy(inv[count].medicineName, name);
            printf("Quantity: "); scanf("%d", &inv[count].quantityAvailable);
            printf("Unit Price: "); scanf("%f", &inv[count].unitPrice);
            printf("Reorder Level: "); scanf("%d", &inv[count].reorderLevel);
            printf("Expiry (MM YYYY): "); scanf("%d %d", &inv[count].expiry.month, &inv[count].expiry.year);
            count++;
        } else if (choice == 2) {
            char name[40];
            printf("Name to remove: "); scanf(" %[^\n]", name);
            int idx = -1;
            for (int i = 0; i < count; i++) if (strCaseEqual(inv[i].medicineName, name)) { idx = i; break; }
            if (idx == -1) { printf("Not found.\n"); continue; }
            for (int i = idx; i < count - 1; i++) inv[i] = inv[i + 1];
            count--;
            inv = (Medicine *)realloc(inv, count * sizeof(Medicine));
            printf("Removed.\n");
        } else if (choice == 3) {
            char name[40]; int qty;
            printf("Medicine to sell: "); scanf(" %[^\n]", name);
            int idx = -1;
            for (int i = 0; i < count; i++) if (strCaseEqual(inv[i].medicineName, name)) { idx = i; break; }
            if (idx == -1) { printf("Not found.\n"); continue; }
            printf("Quantity to sell: "); scanf("%d", &qty);
            if (qty > inv[idx].quantityAvailable) {
                printf("Error: Only %d units in stock.\n", inv[idx].quantityAvailable);
            } else {
                inv[idx].quantityAvailable -= qty;
                printf("Sold! Bill Amount: Rs. %.2f\n", qty * inv[idx].unitPrice);
            }
        } else if (choice == 4) {
            char name[40]; int qty;
            printf("Medicine to restock: "); scanf(" %[^\n]", name);
            int idx = -1;
            for (int i = 0; i < count; i++) if (strCaseEqual(inv[i].medicineName, name)) { idx = i; break; }
            if (idx == -1) { printf("Not found.\n"); continue; }
            printf("Quantity to add: "); scanf("%d", &qty);
            inv[idx].quantityAvailable += qty;
            printf("Restocked. New quantity: %d\n", inv[idx].quantityAvailable);
        } else if (choice == 5) {
            char name[40];
            printf("Search name: "); scanf(" %[^\n]", name);
            int found = 0;
            for (int i = 0; i < count; i++) {
                if (strCaseEqual(inv[i].medicineName, name)) {
                    printf("Found: %s | Qty: %d | Price: Rs. %.2f | Expiry: %02d/%04d\n",
                           inv[i].medicineName, inv[i].quantityAvailable, inv[i].unitPrice,
                           inv[i].expiry.month, inv[i].expiry.year);
                    found = 1; break;
                }
            }
            if (!found) printf("Medicine not found.\n");
        } else if (choice == 6 && count > 0) {
            float totalVal = 0, maxVal = -1;
            int maxIdx = 0;
            printf("\n--- Low Stock Alerts ---\n");
            for (int i = 0; i < count; i++) {
                float val = inv[i].quantityAvailable * inv[i].unitPrice;
                totalVal += val;
                if (val > maxVal) { maxVal = val; maxIdx = i; }
                if (inv[i].quantityAvailable < inv[i].reorderLevel) {
                    printf("LOW STOCK: %s (%d left, reorder at %d)\n",
                           inv[i].medicineName, inv[i].quantityAvailable, inv[i].reorderLevel);
                }
            }
            printf("Total Inventory Value: Rs. %.2f\n", totalVal);
            printf("Highest Stock Value  : %s (Rs. %.2f)\n", inv[maxIdx].medicineName, maxVal);
        } else if (choice == 7) {
            int curM, curY;
            printf("Current Month and Year (MM YYYY): "); scanf("%d %d", &curM, &curY);
            int curTotal = curY * 12 + curM;
            for (int i = 0; i < count; i++) {
                int expTotal = inv[i].expiry.year * 12 + inv[i].expiry.month;
                if (expTotal < curTotal) {
                    printf("EXPIRED: %s (%02d/%04d)\n", inv[i].medicineName, inv[i].expiry.month, inv[i].expiry.year);
                } else if (expTotal - curTotal <= 3) {
                    printf("EXPIRING SOON (<=3 mos): %s (%02d/%04d)\n", inv[i].medicineName, inv[i].expiry.month, inv[i].expiry.year);
                }
            }
        }
    } while (choice != 0);

    printf("\n--- Final Complete Inventory ---\n");
    displayInventory(inv, count);
    free(inv);
    return 0;
}
