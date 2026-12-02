#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int hour;
    int minute;
    float temperature;
} Reading;

void inp(Reading *r, Reading *pv)
{
    int ok;
    do {
        printf("Time (hh mm): ");
        scanf("%d %d", &r->hour, &r->minute);
        ok = 1;
        if (r->hour < 0 || r->hour > 23 || r->minute < 0 || r->minute > 59) {
            printf("Invalid time. Hour 0-23, minute 0-59.\n");
            ok = 0;
        } else if (pv != NULL && r->hour * 60 + r->minute < pv->hour * 60 + pv->minute) {
            printf("Rejected: time is earlier than the previous reading (%02d:%02d).\n", pv->hour, pv->minute);
            ok = 0;
        }
    } while (!ok);
    printf("Temperature (C): ");
    scanf("%f", &r->temperature);
}

void shw(Reading *r, int n, float hi, float lo)
{
    int i;
    if (n == 0) {
        printf("No readings recorded.\n");
        return;
    }
    printf("\n%-5s %-7s %10s  %s\n", "No", "Time", "Temp (C)", "Status");
    printf("------------------------------------\n");
    for (i = 0; i < n; i++) {
        printf("%-5d %02d:%02d   %10.1f  ", i + 1, r[i].hour, r[i].minute, r[i].temperature);
        if (r[i].temperature > hi)
            printf("HIGH ALERT\n");
        else if (r[i].temperature < lo)
            printf("LOW ALERT\n");
        else
            printf("Normal\n");
    }
}

void rpt(Reading *r, int n, float hi, float lo)
{
    int i, mx = 0, mn = 0, ha = 0, la = 0, sc = 0, cr = 0, br = 0, cs = 0, bs = 0;
    float sm = 0, df, ad;

    shw(r, n, hi, lo);
    if (n == 0)
        return;

    for (i = 0; i < n; i++) {
        sm += r[i].temperature;
        if (r[i].temperature > r[mx].temperature)
            mx = i;
        if (r[i].temperature < r[mn].temperature)
            mn = i;
        if (r[i].temperature > hi)
            ha++;
        if (r[i].temperature < lo)
            la++;
    }

    printf("\n========== DAILY SUMMARY ==========\n");
    printf("Total readings      : %d\n", n);
    printf("Highest temperature : %.1f C at %02d:%02d\n", r[mx].temperature, r[mx].hour, r[mx].minute);
    printf("Lowest temperature  : %.1f C at %02d:%02d\n", r[mn].temperature, r[mn].hour, r[mn].minute);
    printf("Average temperature : %.2f C\n", sm / n);
    printf("Temperature range   : %.1f C\n", r[mx].temperature - r[mn].temperature);
    printf("High alerts (> %.1f) : %d\n", hi, ha);
    printf("Low alerts  (< %.1f) : %d\n", lo, la);

    printf("\nSudden changes (more than 5 C):\n");
    for (i = 1; i < n; i++) {
        df = r[i].temperature - r[i - 1].temperature;
        ad = df < 0 ? -df : df;
        if (ad > 5) {
            printf("  %02d:%02d (%.1f) -> %02d:%02d (%.1f) : %+.1f C\n", r[i - 1].hour, r[i - 1].minute,
                   r[i - 1].temperature, r[i].hour, r[i].minute, r[i].temperature, df);
            sc++;
        }
    }
    if (sc == 0)
        printf("  None\n");

    for (i = 0; i < n; i++) {
        if (r[i].temperature > hi) {
            if (cr == 0)
                cs = i;
            cr++;
            if (cr > br) {
                br = cr;
                bs = cs;
            }
        } else {
            cr = 0;
        }
    }
    if (br > 0)
        printf("\nLongest alert period: %d consecutive reading(s), from %02d:%02d to %02d:%02d\n",
               br, r[bs].hour, r[bs].minute, r[bs + br - 1].hour, r[bs + br - 1].minute);
    else
        printf("\nLongest alert period: none (no readings above high threshold)\n");
    printf("===================================\n");
}

int main()
{
    Reading *r, *t;
    int n, op, i, k;
    float hi, lo;

    do {
        printf("Enter low alert threshold (C): ");
        scanf("%f", &lo);
        printf("Enter high alert threshold (C): ");
        scanf("%f", &hi);
        if (lo >= hi)
            printf("High threshold must be greater than low threshold.\n");
    } while (lo >= hi);

    do {
        printf("Enter number of initial readings: ");
        scanf("%d", &n);
    } while (n < 1);

    r = malloc(n * sizeof(Reading));
    if (r == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }
    for (i = 0; i < n; i++) {
        printf("\nReading %d\n", i + 1);
        inp(&r[i], i > 0 ? &r[i - 1] : NULL);
    }

    do {
        printf("\n===== WEATHER STATION =====\n");
        printf("1. Append readings\n");
        printf("2. Delete a reading\n");
        printf("3. Show all readings\n");
        printf("4. Summary report\n");
        printf("0. Exit\n");
        printf("Choice: ");
        scanf("%d", &op);

        switch (op) {
        case 1:
            printf("How many readings to add? ");
            scanf("%d", &k);
            if (k < 1)
                break;
            t = realloc(r, (n + k) * sizeof(Reading));
            if (t == NULL) {
                printf("Memory allocation failed.\n");
                break;
            }
            r = t;
            for (i = 0; i < k; i++) {
                printf("\nReading %d\n", n + 1);
                inp(&r[n], n > 0 ? &r[n - 1] : NULL);
                n++;
            }
            break;
        case 2:
            if (n == 0) {
                printf("No readings to delete.\n");
                break;
            }
            shw(r, n, hi, lo);
            printf("Reading number to delete: ");
            scanf("%d", &k);
            if (k < 1 || k > n) {
                printf("Invalid reading number.\n");
                break;
            }
            for (i = k - 1; i < n - 1; i++)
                r[i] = r[i + 1];
            n--;
            if (n == 0) {
                free(r);
                r = NULL;
            } else {
                t = realloc(r, n * sizeof(Reading));
                if (t != NULL)
                    r = t;
            }
            printf("Reading deleted.\n");
            break;
        case 3:
            shw(r, n, hi, lo);
            break;
        case 4:
            rpt(r, n, hi, lo);
            break;
        case 0:
            break;
        default:
            printf("Invalid choice.\n");
        }
    } while (op != 0);

    rpt(r, n, hi, lo);
    free(r);
    return 0;
}
