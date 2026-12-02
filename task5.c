#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char *studentName;
    char rollNumber[15];
    char seatNumber[12];
    int hallNumber;
} Seat;

int isValidRoll(const char *roll)
{
    int i = 0;
    while (roll[i] != '\0') {
        if (!isalnum((unsigned char)roll[i]))
            return 0;
        i++;
    }
    return i >= 6 && i <= 12;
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

int fnd(Seat *s, int n, const char *r)
{
    int i;
    for (i = 0; i < n; i++)
        if (cmi(s[i].rollNumber, r) == 0)
            return i;
    return -1;
}

void srt(Seat *s, int n)
{
    int i, j;
    Seat t;
    for (i = 0; i < n - 1; i++)
        for (j = 0; j < n - 1 - i; j++)
            if (cmi(s[j].rollNumber, s[j + 1].rollNumber) > 0) {
                t = s[j];
                s[j] = s[j + 1];
                s[j + 1] = t;
            }
}

void gen(Seat *s, int n, int cap)
{
    int i;
    srt(s, n);
    for (i = 0; i < n; i++) {
        s[i].hallNumber = i / cap + 1;
        snprintf(s[i].seatNumber, sizeof(s[i].seatNumber), "H%d-S%02d", s[i].hallNumber, i % cap + 1);
    }
}

void inp(Seat *s, int n)
{
    char bf[100];
    while (1) {
        printf("Roll number: ");
        scanf(" %99s", bf);
        if (!isValidRoll(bf))
            printf("Invalid roll number. Use 6-12 letters/digits only.\n");
        else if (fnd(s, n, bf) != -1)
            printf("Roll number %s is already registered.\n", bf);
        else
            break;
    }
    strcpy(s[n].rollNumber, bf);
    printf("Student name: ");
    scanf(" %99[^\n]", bf);
    s[n].studentName = malloc(strlen(bf) + 1);
    if (s[n].studentName == NULL) {
        printf("Memory allocation failed.\n");
        exit(1);
    }
    strcpy(s[n].studentName, bf);
}

void shw(Seat *s, int n)
{
    int i, hl = 0;
    if (n == 0) {
        printf("No students registered.\n");
        return;
    }
    for (i = 0; i < n; i++) {
        if (s[i].hallNumber != hl) {
            hl = s[i].hallNumber;
            printf("\n========== HALL %d ==========\n", hl);
            printf("%-10s %-14s %s\n", "Seat", "Roll No", "Name");
            printf("-----------------------------------------\n");
        }
        printf("%-10s %-14s %s\n", s[i].seatNumber, s[i].rollNumber, s[i].studentName);
    }
}

int main()
{
    Seat *s, *t;
    int n, cap, op, i, k;
    char bf[100];

    do {
        printf("Enter hall capacity (seats per hall): ");
        scanf("%d", &cap);
    } while (cap < 1);
    do {
        printf("Enter number of students to register: ");
        scanf("%d", &n);
    } while (n < 1);

    s = malloc(n * sizeof(Seat));
    if (s == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }
    for (i = 0; i < n; i++) {
        printf("\nStudent %d\n", i + 1);
        inp(s, i);
    }
    gen(s, n, cap);

    do {
        printf("\n===== EXAM SEATING =====\n");
        printf("1. Add late registrations\n");
        printf("2. Remove a student\n");
        printf("3. Search by roll number\n");
        printf("4. Display seating plan\n");
        printf("0. Exit\n");
        printf("Choice: ");
        scanf("%d", &op);

        switch (op) {
        case 1:
            printf("How many students to add? ");
            scanf("%d", &k);
            if (k < 1) {
                printf("Nothing added.\n");
                break;
            }
            t = realloc(s, (n + k) * sizeof(Seat));
            if (t == NULL) {
                printf("Memory allocation failed.\n");
                break;
            }
            s = t;
            for (i = 0; i < k; i++) {
                printf("\nNew student %d\n", i + 1);
                inp(s, n);
                n++;
            }
            gen(s, n, cap);
            printf("Seats regenerated.\n");
            break;
        case 2:
            printf("Roll number to remove: ");
            scanf(" %99s", bf);
            k = fnd(s, n, bf);
            if (k == -1) {
                printf("Student not found.\n");
                break;
            }
            printf("Removed %s (%s).\n", s[k].studentName, s[k].rollNumber);
            free(s[k].studentName);
            for (i = k; i < n - 1; i++)
                s[i] = s[i + 1];
            n--;
            if (n == 0) {
                free(s);
                s = NULL;
            } else {
                t = realloc(s, n * sizeof(Seat));
                if (t != NULL)
                    s = t;
            }
            gen(s, n, cap);
            break;
        case 3:
            printf("Roll number to search: ");
            scanf(" %99s", bf);
            k = fnd(s, n, bf);
            if (k == -1)
                printf("Student not found.\n");
            else
                printf("%s (%s) -> Hall %d, Seat %s\n", s[k].studentName, s[k].rollNumber, s[k].hallNumber, s[k].seatNumber);
            break;
        case 4:
            shw(s, n);
            break;
        case 0:
            break;
        default:
            printf("Invalid choice.\n");
        }
    } while (op != 0);

    printf("\nFINAL SEATING PLAN\n");
    shw(s, n);

    for (i = 0; i < n; i++)
        free(s[i].studentName);
    free(s);

    return 0;
}
