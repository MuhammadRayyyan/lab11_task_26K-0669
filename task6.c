#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    int hour;
    int minute;
    float temperature;
} Reading;

int main() {
    float highThresh, lowThresh;
    printf("Enter High Alert Threshold (C): "); scanf("%f", &highThresh);
    printf("Enter Low Alert Threshold (C) : "); scanf("%f", &lowThresh);

    Reading *readings = NULL;
    int count = 0, choice;

    do {
        printf("\n1. Add Reading  2. Delete Reading  3. Summary Report  0. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            int h, m;
            float t;
            printf("Enter Hour (0-23), Minute (0-59), Temp (C): ");
            scanf("%d %d %f", &h, &m, &t);

            if (h < 0 || h > 23 || m < 0 || m > 59) {
                printf("Invalid time!\n");
                continue;
            }
            if (count > 0) {
                int prevMins = readings[count - 1].hour * 60 + readings[count - 1].minute;
                int currMins = h * 60 + m;
                if (currMins < prevMins) {
                    printf("Rejected: Time is earlier than previous reading.\n");
                    continue;
                }
            }
            readings = (Reading *)realloc(readings, (count + 1) * sizeof(Reading));
            readings[count].hour = h;
            readings[count].minute = m;
            readings[count].temperature = t;
            count++;
        } else if (choice == 2) {
            if (count == 0) { printf("No readings to delete.\n"); continue; }
            int idx;
            printf("Enter index to delete (1 to %d): ", count);
            scanf("%d", &idx);
            if (idx < 1 || idx > count) { printf("Invalid index.\n"); continue; }
            for (int i = idx - 1; i < count - 1; i++) readings[i] = readings[i + 1];
            count--;
            readings = (Reading *)realloc(readings, count * sizeof(Reading));
            printf("Reading deleted.\n");
        } else if (choice == 3) {
            if (count == 0) { printf("No readings recorded.\n"); continue; }
            int maxIdx = 0, minIdx = 0, highCount = 0, lowCount = 0;
            int curStreak = 0, maxStreak = 0;
            float sum = 0.0f;

            printf("\n--- All Readings ---\n");
            for (int i = 0; i < count; i++) {
                printf("%d) %02d:%02d - %.2f C\n", i + 1, readings[i].hour, readings[i].minute, readings[i].temperature);
                sum += readings[i].temperature;
                if (readings[i].temperature > readings[maxIdx].temperature) maxIdx = i;
                if (readings[i].temperature < readings[minIdx].temperature) minIdx = i;

                if (readings[i].temperature > highThresh) {
                    highCount++;
                    curStreak++;
                    if (curStreak > maxStreak) maxStreak = curStreak;
                } else {
                    curStreak = 0;
                }
                if (readings[i].temperature < lowThresh) lowCount++;

                if (i > 0 && fabsf(readings[i].temperature - readings[i - 1].temperature) > 5.0f) {
                    printf("   [!] Sudden change (>5 C) between reading %d and %d!\n", i, i + 1);
                }
            }
            printf("\nHighest Temp: %.2f C at %02d:%02d\n", readings[maxIdx].temperature, readings[maxIdx].hour, readings[maxIdx].minute);
            printf("Lowest Temp : %.2f C at %02d:%02d\n", readings[minIdx].temperature, readings[minIdx].hour, readings[minIdx].minute);
            printf("Average Temp: %.2f C | Range: %.2f C\n", sum / count, readings[maxIdx].temperature - readings[minIdx].temperature);
            printf("High Alerts : %d | Low Alerts: %d\n", highCount, lowCount);
            printf("Longest Continuous High-Alert Streak: %d readings\n", maxStreak);
        }
    } while (choice != 0);

    free(readings);
    return 0;
}
