#include <stdio.h>
#include <ctype.h>

typedef struct {
    char deviceName[30];
    char deviceType;
    float powerRating;
    int isOn;
    int level;
    float hoursUsed;
} Device;

void toggleDevice(Device *d) {
    if (d->isOn) {
        d->isOn = 0;
        d->level = 0;
    } else {
        d->isOn = 1;
        d->level = 3;
    }
}

void setLevel(Device *d, int newLevel) {
    if (newLevel < 0 || newLevel > 5) {
        printf("Error: Level must be between 0 and 5.\n");
        return;
    }
    if (!d->isOn) {
        printf("Error: %s is OFF. Turn it ON first.\n", d->deviceName);
        return;
    }
    d->level = newLevel;
}

float calculatePowerUsage(Device *d, float hours) {
    if (!d->isOn) return 0.0f;
    return d->powerRating * hours * (d->level / 5.0f);
}

void updateHours(Device *d, float hours) {
    if (d->isOn) {
        d->hoursUsed += hours;
    }
}

void printDeviceStatus(Device *d) {
    const char *typeStr = (d->deviceType == 'L') ? "Light" :
                          (d->deviceType == 'F') ? "Fan" : "AC";
    printf("%s [%s] : %s (Level %d) : %.0fW : %.1f hrs\n",
           d->deviceName, typeStr, d->isOn ? "ON" : "OFF",
           d->level, d->powerRating, d->hoursUsed);
}

void masterOff(Device *devices, int n) {
    for (int i = 0; i < n; i++) {
        (devices + i)->isOn = 0;
        (devices + i)->level = 0;
    }
}

int main() {
    int n;
    printf("Enter number of devices: ");
    scanf("%d", &n);
    Device devices[50];

    for (int i = 0; i < n; i++) {
        Device *ptr = &devices[i];
        printf("\nDevice %d:\n", i + 1);
        printf("Name: "); scanf(" %[^\n]", ptr->deviceName);
        printf("Type (L=Light, F=Fan, C=AC): "); scanf(" %c", &ptr->deviceType);
        ptr->deviceType = toupper(ptr->deviceType);
        printf("Power Rating (Watts): "); scanf("%f", &ptr->powerRating);
        printf("State (1=ON, 0=OFF): "); scanf("%d", &ptr->isOn);
        printf("Level (0-5): "); scanf("%d", &ptr->level);
        if (!ptr->isOn) ptr->level = 0;
        printf("Hours Used Today: "); scanf("%f", &ptr->hoursUsed);
    }

    if (n > 0) {
        toggleDevice(&devices[0]);
        setLevel(&devices[0], 4);
        updateHours(&devices[0], 1.5f);
    }

    int onCount = 0;
    float totalWh = 0.0f, maxPower = -1.0f;
    Device *maxPowerDev = &devices[0];
    Device *maxHoursDev = &devices[0];

    printf("\n--- Device Statuses ---\n");
    for (int i = 0; i < n; i++) {
        Device *ptr = &devices[i];
        printDeviceStatus(ptr);

        if (ptr->isOn) onCount++;
        float usage = calculatePowerUsage(ptr, ptr->hoursUsed);
        totalWh += usage;

        if (usage > maxPower) {
            maxPower = usage;
            maxPowerDev = ptr;
        }
        if (ptr->hoursUsed > maxHoursDev->hoursUsed) {
            maxHoursDev = ptr;
        }
    }

    printf("\nDevices ON: %d\n", onCount);
    printf("Highest Power Consumer: %s (%.2f Wh)\n", maxPowerDev->deviceName, maxPower);
    printf("Total Power Consumption: %.2f Wh\n", totalWh);

    if (maxHoursDev->hoursUsed > 8.0f) {
        printf("WARNING: %s exceeded 8 hours of usage (%.1f hrs)!\n",
               maxHoursDev->deviceName, maxHoursDev->hoursUsed);
    }

    float dailyCost = (totalWh / 1000.0f) * 15.0f;
    printf("Total Daily Energy Cost (Rs. 15/kWh): Rs. %.2f\n", dailyCost);

    masterOff(devices, n);
    printf("\nMaster OFF executed. All devices are now OFF.\n");

    return 0;
}
