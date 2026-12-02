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

const char *tn(char t)
{
    if (t == 'E')
        return "Economy";
    if (t == 'S')
        return "Sedan";
    return "Luxury";
}

float hrt(char t)
{
    if (t == 'E')
        return 500;
    if (t == 'S')
        return 800;
    return 1500;
}

float drt(char t)
{
    if (t == 'E')
        return 8000;
    if (t == 'S')
        return 13000;
    return 25000;
}

int fl(char t)
{
    if (t == 'E')
        return 5;
    if (t == 'S')
        return 3;
    return 2;
}

int ti(char t)
{
    if (t == 'E')
        return 0;
    if (t == 'S')
        return 1;
    return 2;
}

int hrs(Rental *p)
{
    return p->unit == 'D' ? p->duration * 24 : p->duration;
}

float cst(Rental *p, float *bs, float *dp, float *ds, float *tx)
{
    int h = hrs(p);
    *bs = p->unit == 'D' ? p->duration * drt(p->carType) : p->duration * hrt(p->carType);
    if (h > 7 * 24)
        *dp = 10;
    else if (h > 3 * 24)
        *dp = 5;
    else
        *dp = 0;
    *ds = *bs * *dp / 100;
    *tx = (*bs - *ds) * 0.16f;
    return *bs - *ds + *tx;
}

void inv(Rental *p, int no)
{
    float bs, dp, ds, tx;
    cst(p, &bs, &dp, &ds, &tx);
    printf("\n------------- INVOICE #%d -------------\n", no);
    printf("Customer     : %s\n", p->customerName);
    printf("Car type     : %s\n", tn(p->carType));
    printf("Duration     : %d %s (%d hours)\n", p->duration, p->unit == 'D' ? "day(s)" : "hour(s)", hrs(p));
    if (p->unit == 'D')
        printf("Rate         : Rs. %.2f per day\n", drt(p->carType));
    else
        printf("Rate         : Rs. %.2f per hour\n", hrt(p->carType));
    printf("Base amount  : Rs. %10.2f\n", bs);
    printf("Discount %2.0f%% : Rs. %10.2f\n", dp, ds);
    printf("After disc.  : Rs. %10.2f\n", bs - ds);
    printf("Sales tax 16%%: Rs. %10.2f\n", tx);
    printf("TOTAL        : Rs. %10.2f\n", p->totalCost);
    printf("----------------------------------------\n");
}

void sum(Rental *r, int n)
{
    Rental *p, *mx = NULL;
    int th = 0, i;
    float rv = 0, tr[3] = {0, 0, 0};
    char tp[3] = {'E', 'S', 'L'};

    if (n == 0) {
        printf("No rentals today.\n");
        return;
    }
    for (p = r; p < r + n; p++) {
        th += hrs(p);
        rv += p->totalCost;
        tr[ti(p->carType)] += p->totalCost;
        if (mx == NULL || hrs(p) > hrs(mx))
            mx = p;
    }

    printf("\n============ DAY SUMMARY ============\n");
    printf("Cost per customer:\n");
    for (p = r; p < r + n; p++)
        printf("  %-25s Rs. %.2f\n", p->customerName, p->totalCost);
    printf("\nTotal rentals        : %d\n", n);
    printf("Total rental time    : %d hours\n", th);
    printf("Average duration     : %.2f hours\n", (float)th / n);
    printf("Longest rental       : %d hours by %s\n", hrs(mx), mx->customerName);
    printf("Total revenue        : Rs. %.2f\n", rv);
    printf("\nRevenue by car type:\n");
    for (i = 0; i < 3; i++)
        printf("  %-8s Rs. %.2f\n", tn(tp[i]), tr[i]);
    printf("=====================================\n");
}

int main()
{
    Rental *r = NULL, *t, *p, tm;
    int n = 0, op, i, us;
    float bs, dp, ds, tx;

    do {
        printf("\n===== CAR RENTAL =====\n");
        printf("1. New rental\n");
        printf("2. Show all invoices\n");
        printf("3. Day summary\n");
        printf("4. Fleet availability\n");
        printf("0. End of day (invoices + summary)\n");
        printf("Choice: ");
        scanf("%d", &op);

        switch (op) {
        case 1:
            printf("Customer name: ");
            scanf(" %49[^\n]", tm.customerName);
            do {
                printf("Car type (E = Economy, S = Sedan, L = Luxury): ");
                scanf(" %c", &tm.carType);
                tm.carType = toupper(tm.carType);
            } while (tm.carType != 'E' && tm.carType != 'S' && tm.carType != 'L');
            us = 0;
            for (p = r; p < r + n; p++)
                if (p->carType == tm.carType)
                    us++;
            if (us >= fl(tm.carType)) {
                printf("Rejected: no %s car available (fleet of %d all rented).\n", tn(tm.carType), fl(tm.carType));
                break;
            }
            do {
                printf("Rent by (H = hours, D = days): ");
                scanf(" %c", &tm.unit);
                tm.unit = toupper(tm.unit);
            } while (tm.unit != 'H' && tm.unit != 'D');
            do {
                printf("Duration: ");
                scanf("%d", &tm.duration);
            } while (tm.duration < 1);
            tm.totalCost = cst(&tm, &bs, &dp, &ds, &tx);
            t = realloc(r, (n + 1) * sizeof(Rental));
            if (t == NULL) {
                printf("Memory allocation failed.\n");
                break;
            }
            r = t;
            r[n] = tm;
            n++;
            printf("Rental recorded. Total payable: Rs. %.2f\n", tm.totalCost);
            break;
        case 2:
            if (n == 0)
                printf("No rentals today.\n");
            for (i = 0; i < n; i++)
                inv(&r[i], i + 1);
            break;
        case 3:
            sum(r, n);
            break;
        case 4:
            printf("\n%-8s %5s %7s %9s\n", "Type", "Fleet", "Rented", "Available");
            for (i = 0; i < 3; i++) {
                char ct = "ESL"[i];
                us = 0;
                for (p = r; p < r + n; p++)
                    if (p->carType == ct)
                        us++;
                printf("%-8s %5d %7d %9d\n", tn(ct), fl(ct), us, fl(ct) - us);
            }
            break;
        case 0:
            for (i = 0; i < n; i++)
                inv(&r[i], i + 1);
            sum(r, n);
            break;
        default:
            printf("Invalid choice.\n");
        }
    } while (op != 0);

    free(r);
    return 0;
}
