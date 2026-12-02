#include <stdio.h>
#include <ctype.h>

#define MX 20

typedef struct {
    char deviceName[30];
    char deviceType;
    float powerRating;
    int isOn;
    int level;
    float hoursUsed;
} Device;

const char *tn(char t)
{
    if (t == 'L')
        return "Light";
    if (t == 'F')
        return "Fan";
    return "AC";
}

void toggleDevice(Device *d)
{
    if (d->isOn) {
        d->isOn = 0;
        d->level = 0;
    } else {
        d->isOn = 1;
        d->level = 3;
    }
}

void setLevel(Device *d, int newLevel)
{
    if (newLevel < 0 || newLevel > 5) {
        printf("Rejected: level must be between 0 and 5.\n");
        return;
    }
    if (!d->isOn) {
        printf("Rejected: %s is OFF. Turn it ON first.\n", d->deviceName);
        return;
    }
    d->level = newLevel;
    printf("%s level set to %d.\n", d->deviceName, newLevel);
}

float calculatePowerUsage(Device *d, float hours)
{
    if (d->isOn)
        return d->powerRating * hours * (d->level / 5.0f);
    return 0;
}

void updateHours(Device *d, float hours)
{
    if (d->isOn) {
        d->hoursUsed += hours;
        printf("%s hours updated to %.1f.\n", d->deviceName, d->hoursUsed);
    } else {
        printf("Rejected: %s is OFF, hours not added.\n", d->deviceName);
    }
}

void printDeviceStatus(Device *d)
{
    printf("%s [%s] : %s (Level %d) : %.0fW : %.1f hrs\n", d->deviceName, tn(d->deviceType),
           d->isOn ? "ON" : "OFF", d->level, d->powerRating, d->hoursUsed);
}

void masterOff(Device *devices, int n)
{
    Device *p;
    for (p = devices; p < devices + n; p++) {
        if (p->isOn)
            toggleDevice(p);
    }
    printf("All devices have been turned OFF.\n");
}

int pk(Device *dv, int n)
{
    int i, k;
    for (i = 0; i < n; i++)
        printf("%d. %s\n", i + 1, dv[i].deviceName);
    do {
        printf("Select device (1-%d): ", n);
        scanf("%d", &k);
    } while (k < 1 || k > n);
    return k - 1;
}

int main()
{
    Device dv[MX];
    Device *ptr, *mx, *hp;
    int n, i, k, op, on;
    float hr, pw, mp, tp;

    do {
        printf("Enter number of devices (1-%d): ", MX);
        scanf("%d", &n);
    } while (n < 1 || n > MX);

    for (i = 0; i < n; i++) {
        ptr = &dv[i];
        printf("\nDevice %d\n", i + 1);
        printf("Name: ");
        scanf(" %29[^\n]", ptr->deviceName);
        do {
            printf("Type (L = Light, F = Fan, C = AC): ");
            scanf(" %c", &ptr->deviceType);
            ptr->deviceType = toupper(ptr->deviceType);
        } while (ptr->deviceType != 'L' && ptr->deviceType != 'F' && ptr->deviceType != 'C');
        do {
            printf("Power rating (W): ");
            scanf("%f", &ptr->powerRating);
        } while (ptr->powerRating <= 0);
        do {
            printf("Is it ON? (1 = ON, 0 = OFF): ");
            scanf("%d", &ptr->isOn);
        } while (ptr->isOn != 0 && ptr->isOn != 1);
        if (ptr->isOn) {
            do {
                printf("Level (0-5): ");
                scanf("%d", &ptr->level);
            } while (ptr->level < 0 || ptr->level > 5);
        } else {
            ptr->level = 0;
        }
        do {
            printf("Hours used today: ");
            scanf("%f", &ptr->hoursUsed);
        } while (ptr->hoursUsed < 0);
    }

    do {
        printf("\n===== SMART HOME HUB =====\n");
        printf("1. Toggle device ON/OFF\n");
        printf("2. Set device level\n");
        printf("3. Add usage hours\n");
        printf("4. Show all device status\n");
        printf("5. Power and energy report\n");
        printf("6. Master OFF\n");
        printf("0. Exit\n");
        printf("Choice: ");
        scanf("%d", &op);

        switch (op) {
        case 1:
            k = pk(dv, n);
            toggleDevice(&dv[k]);
            printDeviceStatus(&dv[k]);
            break;
        case 2:
            k = pk(dv, n);
            printf("New level (0-5): ");
            scanf("%d", &i);
            setLevel(&dv[k], i);
            break;
        case 3:
            k = pk(dv, n);
            printf("Hours to add: ");
            scanf("%f", &hr);
            if (hr <= 0)
                printf("Rejected: hours must be positive.\n");
            else
                updateHours(&dv[k], hr);
            break;
        case 4:
            printf("\n");
            for (i = 0; i < n; i++) {
                ptr = &dv[i];
                printDeviceStatus(ptr);
            }
            break;
        case 5:
            on = 0;
            tp = 0;
            mp = -1;
            mx = &dv[0];
            hp = &dv[0];
            for (i = 0; i < n; i++) {
                ptr = &dv[i];
                if (ptr->isOn)
                    on++;
                pw = calculatePowerUsage(ptr, ptr->hoursUsed);
                tp += pw;
                if (pw > mp) {
                    mp = pw;
                    mx = ptr;
                }
                if (ptr->hoursUsed > hp->hoursUsed)
                    hp = ptr;
            }
            printf("\nDevices ON            : %d of %d\n", on, n);
            if (mp > 0)
                printf("Highest consumer      : %s (%.2f Wh)\n", mx->deviceName, mp);
            else
                printf("Highest consumer      : none (no power used)\n");
            printf("Total consumption     : %.2f Wh (%.3f kWh)\n", tp, tp / 1000);
            printf("Most used device      : %s (%.1f hrs)\n", hp->deviceName, hp->hoursUsed);
            if (hp->hoursUsed > 8)
                printf("WARNING: %s has been used for more than 8 hours today!\n", hp->deviceName);
            printf("Total daily cost      : Rs. %.2f (at Rs. 15 per kWh)\n", tp / 1000 * 15);
            break;
        case 6:
            masterOff(dv, n);
            break;
        case 0:
            printf("Exiting hub.\n");
            break;
        default:
            printf("Invalid choice.\n");
        }
    } while (op != 0);

    return 0;
}
