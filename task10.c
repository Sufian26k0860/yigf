#include <stdio.h>
#include <stdlib.h>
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

int cmi(const char *a, const char *b)
{
    int i = 0, d;
    while (a[i] != '\0' || b[i] != '\0') {
        d = tolower((unsigned char)a[i]) - tolower((unsigned char)b[i]);
        if (d != 0)
            return d;
        i++;
    }
    return 0;
}

int fnd(Medicine *m, int n, const char *s)
{
    int i;
    for (i = 0; i < n; i++)
        if (cmi(m[i].medicineName, s) == 0)
            return i;
    return -1;
}

int ask(Medicine *m, int n)
{
    char bf[40];
    int k;
    printf("Medicine name: ");
    scanf(" %39[^\n]", bf);
    k = fnd(m, n, bf);
    if (k == -1)
        printf("Medicine \"%s\" not found.\n", bf);
    return k;
}

void inp(Medicine *p, Medicine *m, int n)
{
    while (1) {
        printf("Medicine name: ");
        scanf(" %39[^\n]", p->medicineName);
        if (fnd(m, n, p->medicineName) != -1)
            printf("This medicine already exists. Enter a different name.\n");
        else
            break;
    }
    do {
        printf("Quantity: ");
        scanf("%d", &p->quantityAvailable);
    } while (p->quantityAvailable < 0);
    do {
        printf("Unit price (Rs.): ");
        scanf("%f", &p->unitPrice);
    } while (p->unitPrice <= 0);
    do {
        printf("Reorder level: ");
        scanf("%d", &p->reorderLevel);
    } while (p->reorderLevel < 0);
    do {
        printf("Expiry (mm yyyy): ");
        scanf("%d %d", &p->expiry.month, &p->expiry.year);
    } while (p->expiry.month < 1 || p->expiry.month > 12 || p->expiry.year < 2000);
}

void one(Medicine *p)
{
    printf("\nName          : %s\n", p->medicineName);
    printf("Quantity      : %d\n", p->quantityAvailable);
    printf("Unit price    : Rs. %.2f\n", p->unitPrice);
    printf("Reorder level : %d\n", p->reorderLevel);
    printf("Expiry        : %02d/%04d\n", p->expiry.month, p->expiry.year);
    printf("Stock value   : Rs. %.2f\n", p->quantityAvailable * p->unitPrice);
    if (p->quantityAvailable < p->reorderLevel)
        printf("Status        : LOW STOCK\n");
}

void shw(Medicine *m, int n)
{
    int i;
    if (n == 0) {
        printf("Inventory is empty.\n");
        return;
    }
    printf("\n%-4s %-25s %6s %10s %8s %8s %12s\n", "No", "Medicine", "Qty", "Price", "Reorder", "Expiry", "Value");
    printf("------------------------------------------------------------------------------\n");
    for (i = 0; i < n; i++)
        printf("%-4d %-25.25s %6d %10.2f %8d  %02d/%04d %12.2f\n", i + 1, m[i].medicineName, m[i].quantityAvailable,
               m[i].unitPrice, m[i].reorderLevel, m[i].expiry.month, m[i].expiry.year,
               m[i].quantityAvailable * m[i].unitPrice);
}

int main()
{
    Medicine *m, *t, tm;
    int n, op, i, k, q, cm, cy, df, ct;
    float tv, mv;

    do {
        printf("Enter number of medicines to start with: ");
        scanf("%d", &n);
    } while (n < 1);

    m = malloc(n * sizeof(Medicine));
    if (m == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }
    for (i = 0; i < n; i++) {
        printf("\nMedicine %d\n", i + 1);
        inp(&m[i], m, i);
    }

    do {
        printf("\n===== PHARMACY INVENTORY =====\n");
        printf("1. Add medicine\n");
        printf("2. Remove medicine\n");
        printf("3. Sell\n");
        printf("4. Restock\n");
        printf("5. Total inventory value\n");
        printf("6. Low-stock alerts\n");
        printf("7. Expiry check\n");
        printf("8. Highest stock value\n");
        printf("9. Search medicine\n");
        printf("10. Display inventory\n");
        printf("0. Exit\n");
        printf("Choice: ");
        scanf("%d", &op);

        switch (op) {
        case 1:
            inp(&tm, m, n);
            t = realloc(m, (n + 1) * sizeof(Medicine));
            if (t == NULL) {
                printf("Memory allocation failed.\n");
                break;
            }
            m = t;
            m[n] = tm;
            n++;
            printf("Medicine added.\n");
            break;
        case 2:
            k = ask(m, n);
            if (k == -1)
                break;
            printf("%s removed.\n", m[k].medicineName);
            for (i = k; i < n - 1; i++)
                m[i] = m[i + 1];
            n--;
            if (n == 0) {
                free(m);
                m = NULL;
            } else {
                t = realloc(m, n * sizeof(Medicine));
                if (t != NULL)
                    m = t;
            }
            break;
        case 3:
            k = ask(m, n);
            if (k == -1)
                break;
            printf("Quantity to sell (available %d): ", m[k].quantityAvailable);
            scanf("%d", &q);
            if (q < 1)
                printf("Invalid quantity.\n");
            else if (q > m[k].quantityAvailable)
                printf("Rejected: only %d units in stock.\n", m[k].quantityAvailable);
            else {
                m[k].quantityAvailable -= q;
                printf("Sold %d x %s @ Rs. %.2f\n", q, m[k].medicineName, m[k].unitPrice);
                printf("Bill amount: Rs. %.2f\n", q * m[k].unitPrice);
                if (m[k].quantityAvailable < m[k].reorderLevel)
                    printf("Alert: %s is now below its reorder level.\n", m[k].medicineName);
            }
            break;
        case 4:
            k = ask(m, n);
            if (k == -1)
                break;
            printf("Quantity to add: ");
            scanf("%d", &q);
            if (q < 1)
                printf("Invalid quantity.\n");
            else {
                m[k].quantityAvailable += q;
                printf("%s restocked. New quantity: %d\n", m[k].medicineName, m[k].quantityAvailable);
            }
            break;
        case 5:
            tv = 0;
            for (i = 0; i < n; i++)
                tv += m[i].quantityAvailable * m[i].unitPrice;
            printf("Total inventory value: Rs. %.2f\n", tv);
            break;
        case 6:
            ct = 0;
            for (i = 0; i < n; i++)
                if (m[i].quantityAvailable < m[i].reorderLevel) {
                    printf("LOW STOCK: %s (%d left, reorder level %d)\n", m[i].medicineName,
                           m[i].quantityAvailable, m[i].reorderLevel);
                    ct++;
                }
            if (ct == 0)
                printf("No low-stock medicines.\n");
            break;
        case 7:
            do {
                printf("Current month and year (mm yyyy): ");
                scanf("%d %d", &cm, &cy);
            } while (cm < 1 || cm > 12 || cy < 2000);
            ct = 0;
            printf("\nExpired:\n");
            for (i = 0; i < n; i++) {
                df = (m[i].expiry.year * 12 + m[i].expiry.month) - (cy * 12 + cm);
                if (df < 0) {
                    printf("  %s (expired %02d/%04d)\n", m[i].medicineName, m[i].expiry.month, m[i].expiry.year);
                    ct++;
                }
            }
            if (ct == 0)
                printf("  None\n");
            ct = 0;
            printf("Expiring within 3 months:\n");
            for (i = 0; i < n; i++) {
                df = (m[i].expiry.year * 12 + m[i].expiry.month) - (cy * 12 + cm);
                if (df >= 0 && df <= 3) {
                    printf("  %s (expires %02d/%04d)\n", m[i].medicineName, m[i].expiry.month, m[i].expiry.year);
                    ct++;
                }
            }
            if (ct == 0)
                printf("  None\n");
            break;
        case 8:
            if (n == 0) {
                printf("Inventory is empty.\n");
                break;
            }
            k = 0;
            mv = m[0].quantityAvailable * m[0].unitPrice;
            for (i = 1; i < n; i++)
                if (m[i].quantityAvailable * m[i].unitPrice > mv) {
                    mv = m[i].quantityAvailable * m[i].unitPrice;
                    k = i;
                }
            printf("Highest stock value: %s (Rs. %.2f)\n", m[k].medicineName, mv);
            break;
        case 9:
            k = ask(m, n);
            if (k != -1)
                one(&m[k]);
            break;
        case 10:
            shw(m, n);
            break;
        case 0:
            printf("\nFINAL INVENTORY\n");
            shw(m, n);
            break;
        default:
            printf("Invalid choice.\n");
        }
    } while (op != 0);

    free(m);
    return 0;
}
