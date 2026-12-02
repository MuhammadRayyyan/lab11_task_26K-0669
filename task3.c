#include <stdio.h>
#include <ctype.h>

typedef struct {
    char name[30];
    char classType;
    int health;
    int attack;
    int defense;
    int speed;
    float powerScore;
} Character;

int caseInsensitiveEqual(const char *a, const char *b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (tolower(a[i]) != tolower(b[i])) return 0;
        i++;
    }
    return a[i] == b[i];
}

void printRoster(Character *arr, int n) {
    printf("\n%-20s %-6s %-6s %-6s %-6s %-6s %-10s\n", "Name", "Class", "HP", "ATK", "DEF", "SPD", "PowerScore");
    printf("--------------------------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("%-20s %-6c %-6d %-6d %-6d %-6d %-10.2f\n",
               arr[i].name, arr[i].classType, arr[i].health,
               arr[i].attack, arr[i].defense, arr[i].speed, arr[i].powerScore);
    }
}

void printCharacterCard(Character *c) {
    printf("\n+----------------------------------+\n");
    printf("|       TOP CHARACTER CARD         |\n");
    printf("+----------------------------------+\n");
    printf("| Name        : %-18s |\n", c->name);
    printf("| Class       : %-18c |\n", c->classType);
    printf("| Health (HP) : %-18d |\n", c->health);
    printf("| Attack      : %-18d |\n", c->attack);
    printf("| Defense     : %-18d |\n", c->defense);
    printf("| Speed       : %-18d |\n", c->speed);
    printf("| Power Score : %-18.2f |\n", c->powerScore);
    printf("+----------------------------------+\n");
}

int main() {
    int n;
    printf("Enter number of characters: ");
    scanf("%d", &n);
    Character roster[100];

    for (int i = 0; i < n; i++) {
        printf("\nCharacter %d:\n", i + 1);
        int dup;
        do {
            dup = 0;
            printf("Name: ");
            scanf(" %[^\n]", roster[i].name);
            for (int j = 0; j < i; j++) {
                if (caseInsensitiveEqual(roster[i].name, roster[j].name)) {
                    printf("Duplicate name! Enter a unique name.\n");
                    dup = 1;
                    break;
                }
            }
        } while (dup);

        printf("Class (W/M/A): ");
        scanf(" %c", &roster[i].classType);
        roster[i].classType = toupper(roster[i].classType);

        printf("Health (100-1000): "); scanf("%d", &roster[i].health);
        printf("Attack (10-100): ");   scanf("%d", &roster[i].attack);
        printf("Defense (10-100): ");  scanf("%d", &roster[i].defense);
        printf("Speed (10-100): ");    scanf("%d", &roster[i].speed);
    }

    for (int i = 0; i < n; i++) {
        while (roster[i].health < 100 || roster[i].health > 1000) {
            printf("Invalid HP for %s! Re-enter (100-1000): ", roster[i].name);
            scanf("%d", &roster[i].health);
        }
        while (roster[i].attack < 10 || roster[i].attack > 100) {
            printf("Invalid ATK for %s! Re-enter (10-100): ", roster[i].name);
            scanf("%d", &roster[i].attack);
        }
        while (roster[i].defense < 10 || roster[i].defense > 100) {
            printf("Invalid DEF for %s! Re-enter (10-100): ", roster[i].name);
            scanf("%d", &roster[i].defense);
        }
        while (roster[i].speed < 10 || roster[i].speed > 100) {
            printf("Invalid SPD for %s! Re-enter (10-100): ", roster[i].name);
            scanf("%d", &roster[i].speed);
        }
    }

    for (int i = 0; i < n; i++) {
        roster[i].powerScore = (roster[i].health * 0.3f) + (roster[i].attack * 0.3f) +
                               (roster[i].defense * 0.2f) + (roster[i].speed * 0.2f);
    }

    int maxIdx = 0, idx = 1;
    while (idx < n) {
        if (roster[idx].powerScore > roster[maxIdx].powerScore) {
            maxIdx = idx;
        }
        idx++;
    }
    printf("\nHighest Power Score: %s (%.2f)\n", roster[maxIdx].name, roster[maxIdx].powerScore);

    int warriors = 0, mages = 0, archers = 0;
    for (int i = 0; i < n; i++) {
        if (roster[i].classType == 'W') warriors++;
        else if (roster[i].classType == 'M') mages++;
        else if (roster[i].classType == 'A') archers++;
    }
    printf("Class Counts -> Warriors: %d | Mages: %d | Archers: %d\n", warriors, mages, archers);

    for (int i = 0; i < n; i++) {
        if (roster[i].powerScore > 700 && roster[i].attack > 80) {
            printf("WARNING: %s is overpowered! (Score: %.2f, ATK: %d)\n",
                   roster[i].name, roster[i].powerScore, roster[i].attack);
        }
    }

    printRoster(roster, n);
    printCharacterCard(&roster[maxIdx]);

    return 0;
}
