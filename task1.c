#include <stdio.h>
#include <string.h>

typedef struct {
    char customerName[30];
    int cardNumber;
    int cupsBought;
    float totalSpent;
} LoyaltyCard;

void printCard(LoyaltyCard c) {
    printf("\n============================\n");
    printf("BREW HAVEN LOYALTY CARD\n");
    printf("============================\n");
    printf("Name   : %s\n", c.customerName);
    printf("Card # : %d\n", c.cardNumber);
    printf("Cups   : %d\n", c.cupsBought);
    printf("Spent  : Rs. %.2f\n", c.totalSpent);
    printf("============================\n");
}

void addCups(LoyaltyCard *c, int cups, float pricePerCup) {
    c->cupsBought += cups;
    c->totalSpent += cups * pricePerCup;
}

int main() {
    LoyaltyCard c1, c2;

    printf("Enter details for Customer 1:\n");
    printf("Name: ");
    scanf(" %[^\n]", c1.customerName);
    printf("Card Number: ");
    scanf("%d", &c1.cardNumber);
    printf("Cups Bought: ");
    scanf("%d", &c1.cupsBought);
    printf("Total Spent (Rs.): ");
    scanf("%f", &c1.totalSpent);

    printf("\nEnter details for Customer 2:\n");
    printf("Name: ");
    scanf(" %[^\n]", c2.customerName);
    printf("Card Number: ");
    scanf("%d", &c2.cardNumber);
    printf("Cups Bought: ");
    scanf("%d", &c2.cupsBought);
    printf("Total Spent (Rs.): ");
    scanf("%f", &c2.totalSpent);

    if (c1.cupsBought > c2.cupsBought) {
        printf("\n%s has bought more cups (%d vs %d).\n", c1.customerName, c1.cupsBought, c2.cupsBought);
    } else if (c2.cupsBought > c1.cupsBought) {
        printf("\n%s has bought more cups (%d vs %d).\n", c2.customerName, c2.cupsBought, c1.cupsBought);
    } else {
        printf("\nBoth customers have bought the same number of cups (%d).\n", c1.cupsBought);
    }

    printCard(c1);
    printCard(c2);

    printf("\nAverage spent per cup:\n");
    printf("%s: Rs. %.2f\n", c1.customerName, c1.cupsBought > 0 ? c1.totalSpent / c1.cupsBought : 0.0f);
    printf("%s: Rs. %.2f\n", c2.customerName, c2.cupsBought > 0 ? c2.totalSpent / c2.cupsBought : 0.0f);

    LoyaltyCard *cards[2] = {&c1, &c2};
    printf("\nLoyalty Tiers:\n");
    for (int i = 0; i < 2; i++) {
        int tierCode = (cards[i]->cupsBought < 10) ? 0 :
                       (cards[i]->cupsBought <= 24) ? 1 :
                       (cards[i]->cupsBought <= 49) ? 2 : 3;
        printf("%s: ", cards[i]->customerName);
        switch (tierCode) {
            case 0: printf("Bronze\n"); break;
            case 1: printf("Silver\n"); break;
            case 2: printf("Gold\n"); break;
            case 3: printf("Platinum\n"); break;
        }
    }

    int extraCups;
    float price;
    printf("\nAdd cups for %s (cups pricePerCup): ", c1.customerName);
    scanf("%d %f", &extraCups, &price);
    addCups(&c1, extraCups, price);

    printf("Add cups for %s (cups pricePerCup): ", c2.customerName);
    scanf("%d %f", &extraCups, &price);
    addCups(&c2, extraCups, price);

    for (int i = 0; i < 2; i++) {
        int temp = cards[i]->cupsBought;
        int bonus = 0;
        while (temp >= 10) {
            bonus++;
            temp -= 10;
        }
        cards[i]->cupsBought += bonus;
    }

    printf("\n--- Cards After Bonus Update ---\n");
    printCard(c1);
    printCard(c2);

    return 0;
}
