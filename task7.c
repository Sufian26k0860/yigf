#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

typedef struct {
    int day;
    int month;
    int year;
} Date;

typedef struct {
    char bookTitle[60];
    char memberID[10];
    Date checkoutTime;
    int returnDueDays;
    Date dueDate;
} Checkout;

int lp(int y)
{
    return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0;
}

int dm(int m, int y)
{
    int d[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (m == 2 && lp(y))
        return 29;
    return d[m - 1];
}

int vd(Date d)
{
    return d.year >= 1 && d.month >= 1 && d.month <= 12 && d.day >= 1 && d.day <= dm(d.month, d.year);
}

void rdd(Date *d, const char *ms)
{
    do {
        printf("%s (dd mm yyyy): ", ms);
        scanf("%d %d %d", &d->day, &d->month, &d->year);
        if (!vd(*d))
            printf("Invalid date, try again.\n");
    } while (!vd(*d));
}

void calculateDueDate(Checkout *c)
{
    int i;
    c->dueDate = c->checkoutTime;
    for (i = 0; i < c->returnDueDays; i++) {
        c->dueDate.day++;
        if (c->dueDate.day > dm(c->dueDate.month, c->dueDate.year)) {
            c->dueDate.day = 1;
            c->dueDate.month++;
            if (c->dueDate.month > 12) {
                c->dueDate.month = 1;
                c->dueDate.year++;
            }
        }
    }
}

long dn(Date d)
{
    long t = 0;
    int y, m;
    for (y = 1; y < d.year; y++)
        t += lp(y) ? 366 : 365;
    for (m = 1; m < d.month; m++)
        t += dm(m, d.year);
    return t + d.day;
}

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

int cnt(Checkout *c, int n, const char *id)
{
    int i, k = 0;
    for (i = 0; i < n; i++)
        if (cmi(c[i].memberID, id) == 0)
            k++;
    return k;
}

void shw(Checkout *c, int n)
{
    int i;
    if (n == 0) {
        printf("No books are checked out.\n");
        return;
    }
    printf("\n%-4s %-32s %-10s %-12s %-5s %-12s\n", "No", "Book Title", "Member", "Checked Out", "Days", "Due Date");
    printf("-------------------------------------------------------------------------------\n");
    for (i = 0; i < n; i++)
        printf("%-4d %-32.32s %-10s %02d/%02d/%04d   %-5d %02d/%02d/%04d\n", i + 1, c[i].bookTitle, c[i].memberID,
               c[i].checkoutTime.day, c[i].checkoutTime.month, c[i].checkoutTime.year, c[i].returnDueDays,
               c[i].dueDate.day, c[i].dueDate.month, c[i].dueDate.year);
}

int main()
{
    Checkout *c = NULL, *t, tm;
    Date td;
    int n = 0, op, i, j, k, sn, od;
    long lt;
    float tf;

    do {
        printf("\n===== LIBRARY CHECKOUT LOGGER =====\n");
        printf("1. Check out a book\n");
        printf("2. Return a book\n");
        printf("3. Overdue books and fines\n");
        printf("4. Books per member\n");
        printf("5. Show all checkouts\n");
        printf("0. Exit\n");
        printf("Choice: ");
        scanf("%d", &op);

        switch (op) {
        case 1:
            printf("Member ID: ");
            scanf(" %9s", tm.memberID);
            if (cnt(c, n, tm.memberID) >= 3) {
                printf("Error: member %s already has 3 books checked out.\n", tm.memberID);
                break;
            }
            printf("Book title: ");
            scanf(" %59[^\n]", tm.bookTitle);
            rdd(&tm.checkoutTime, "Checkout date");
            do {
                printf("Return period (days): ");
                scanf("%d", &tm.returnDueDays);
            } while (tm.returnDueDays < 1);
            calculateDueDate(&tm);
            t = realloc(c, (n + 1) * sizeof(Checkout));
            if (t == NULL) {
                printf("Memory allocation failed.\n");
                break;
            }
            c = t;
            c[n] = tm;
            n++;
            printf("Checked out. Due date: %02d/%02d/%04d\n", tm.dueDate.day, tm.dueDate.month, tm.dueDate.year);
            break;
        case 2:
            if (n == 0) {
                printf("No books are checked out.\n");
                break;
            }
            shw(c, n);
            printf("Record number being returned: ");
            scanf("%d", &k);
            if (k < 1 || k > n) {
                printf("Invalid record number.\n");
                break;
            }
            printf("\"%s\" returned by %s.\n", c[k - 1].bookTitle, c[k - 1].memberID);
            for (i = k - 1; i < n - 1; i++)
                c[i] = c[i + 1];
            n--;
            if (n == 0) {
                free(c);
                c = NULL;
            } else {
                t = realloc(c, n * sizeof(Checkout));
                if (t != NULL)
                    c = t;
            }
            break;
        case 3:
            if (n == 0) {
                printf("No books are checked out.\n");
                break;
            }
            rdd(&td, "Today's date");
            od = 0;
            tf = 0;
            printf("\n%-32s %-10s %-12s %-9s %s\n", "Book Title", "Member", "Due Date", "Days Late", "Fine");
            printf("-----------------------------------------------------------------------\n");
            for (i = 0; i < n; i++) {
                lt = dn(td) - dn(c[i].dueDate);
                if (lt > 0) {
                    printf("%-32.32s %-10s %02d/%02d/%04d   %-9ld Rs. %ld\n", c[i].bookTitle, c[i].memberID,
                           c[i].dueDate.day, c[i].dueDate.month, c[i].dueDate.year, lt, lt * 20);
                    tf += lt * 20;
                    od++;
                }
            }
            if (od == 0)
                printf("No overdue books.\n");
            else
                printf("\nOverdue books: %d   Total fines: Rs. %.2f\n", od, tf);
            break;
        case 4:
            if (n == 0) {
                printf("No books are checked out.\n");
                break;
            }
            printf("\n%-10s %s\n", "Member", "Books");
            printf("----------------\n");
            for (i = 0; i < n; i++) {
                sn = 0;
                for (j = 0; j < i; j++)
                    if (cmi(c[j].memberID, c[i].memberID) == 0)
                        sn = 1;
                if (!sn)
                    printf("%-10s %d\n", c[i].memberID, cnt(c, n, c[i].memberID));
            }
            break;
        case 5:
            shw(c, n);
            break;
        case 0:
            break;
        default:
            printf("Invalid choice.\n");
        }
    } while (op != 0);

    free(c);
    return 0;
}
