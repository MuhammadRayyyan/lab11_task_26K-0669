#include <stdio.h>
#include <ctype.h>

struct Address {
    char street[40];
    char city[30];
    char postalCode[10];
};

struct TimeStamp {
    int hour;
    int minute;
    int second;
};

struct PizzaOrder {
    int orderID;
    char customerName[30];
    struct Address address;
    struct TimeStamp orderTime;
    struct TimeStamp deliveryTime;
    char pizzaSize;
    float price;
};

void swapOrders(struct PizzaOrder *a, struct PizzaOrder *b) {
    struct PizzaOrder temp = *a;
    *a = *b;
    *b = temp;
}

void printComparison(struct PizzaOrder *a, struct PizzaOrder *b) {
    printf("\n%-18s | %-25s | %-25s\n", "Field", "Order 1", "Order 2");
    printf("------------------------------------------------------------------------\n");
    printf("%-18s | %-25d | %-25d\n", "Order ID", a->orderID, b->orderID);
    printf("%-18s | %-25s | %-25s\n", "Customer", a->customerName, b->customerName);
    printf("%-18s | %-25s | %-25s\n", "Street", a->address.street, b->address.street);
    printf("%-18s | %-25s | %-25s\n", "City", a->address.city, b->address.city);
    printf("%-18s | %-25s | %-25s\n", "Postal Code", a->address.postalCode, b->address.postalCode);
    printf("%-18s | %02d:%02d:%02d                  | %02d:%02d:%02d\n", "Order Time",
           a->orderTime.hour, a->orderTime.minute, a->orderTime.second,
           b->orderTime.hour, b->orderTime.minute, b->orderTime.second);
    printf("%-18s | %02d:%02d:%02d                  | %02d:%02d:%02d\n", "Delivery Time",
           a->deliveryTime.hour, a->deliveryTime.minute, a->deliveryTime.second,
           b->deliveryTime.hour, b->deliveryTime.minute, b->deliveryTime.second);
    printf("%-18s | %-25c | %-25c\n", "Pizza Size", a->pizzaSize, b->pizzaSize);
    printf("%-18s | Rs. %-21.2f | Rs. %-21.2f\n", "Price", a->price, b->price);
}

int main() {
    struct PizzaOrder o[2];

    for (int i = 0; i < 2; i++) {
        printf("\nEnter details for Order %d:\n", i + 1);
        printf("Order ID: "); scanf("%d", &o[i].orderID);
        printf("Customer Name: "); scanf(" %[^\n]", o[i].customerName);
        printf("Street: "); scanf(" %[^\n]", o[i].address.street);
        printf("City: "); scanf(" %[^\n]", o[i].address.city);
        printf("Postal Code: "); scanf("%s", o[i].address.postalCode);
        printf("Order Time (HH MM SS): ");
        scanf("%d %d %d", &o[i].orderTime.hour, &o[i].orderTime.minute, &o[i].orderTime.second);
        printf("Pizza Size (S/M/L): "); scanf(" %c", &o[i].pizzaSize);
        printf("Price: "); scanf("%f", &o[i].price);
    }

    int cmp = 0;
    for (int i = 0; o[0].address.city[i] != '\0' || o[1].address.city[i] != '\0'; i++) {
        char c1 = tolower(o[0].address.city[i]);
        char c2 = tolower(o[1].address.city[i]);
        if (c1 != c2) {
            cmp = c1 - c2;
            break;
        }
    }
    if (cmp < 0) printf("\nCity first alphabetically: %s\n", o[0].address.city);
    else if (cmp > 0) printf("\nCity first alphabetically: %s\n", o[1].address.city);
    else printf("\nBoth cities are the same.\n");

    for (int i = 0; i < 2; i++) {
        int j = 0, valid = 1;
        while (o[i].address.postalCode[j] != '\0') {
            if (!isdigit(o[i].address.postalCode[j])) {
                valid = 0;
                break;
            }
            j++;
        }
        if (!valid) printf("Order %d Postal Code: Invalid\n", i + 1);
        else printf("Order %d Postal Code: Valid\n", i + 1);
    }

    int sec1 = o[0].orderTime.hour * 3600 + o[0].orderTime.minute * 60 + o[0].orderTime.second;
    int sec2 = o[1].orderTime.hour * 3600 + o[1].orderTime.minute * 60 + o[1].orderTime.second;
    if (sec1 < sec2) printf("Order 1 (%s) was placed earlier.\n", o[0].customerName);
    else if (sec2 < sec1) printf("Order 2 (%s) was placed earlier.\n", o[1].customerName);
    else printf("Both orders were placed at the exact same time.\n");

    printf("\nBefore swap: %s | %s\n", o[0].customerName, o[1].customerName);
    swapOrders(&o[0], &o[1]);
    printf("After swap : %s | %s\n", o[0].customerName, o[1].customerName);

    int minsToAdd;
    do {
        printf("\nEnter minutes to add for delivery (1-120): ");
        scanf("%d", &minsToAdd);
    } while (minsToAdd < 1 || minsToAdd > 120);

    for (int i = 0; i < 2; i++) {
        o[i].deliveryTime = o[i].orderTime;
        o[i].deliveryTime.minute += minsToAdd;
        while (o[i].deliveryTime.minute >= 60) {
            o[i].deliveryTime.minute -= 60;
            o[i].deliveryTime.hour += 1;
            if (o[i].deliveryTime.hour == 24) {
                o[i].deliveryTime.hour = 0;
                printf("Order %d (%s): Next day delivery\n", o[i].orderID, o[i].customerName);
            }
        }
    }

    printComparison(&o[0], &o[1]);

    int maxIdx = 0;
    for (int i = 1; i < 2; i++) {
        if (o[i].price > o[maxIdx].price) maxIdx = i;
    }
    float diff = o[maxIdx].price - o[1 - maxIdx].price;
    printf("\nHigher priced order: %s (Difference: Rs. %.2f)\n", o[maxIdx].customerName, diff);

    return 0;
}
