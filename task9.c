#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int gateID;
    int entries;
    int exits;
    int isOpen;
} Gate;

int ins(Gate *g, int n)
{
    int i, in = 0;
    for (i = 0; i < n; i++)
        in += g[i].entries - g[i].exits;
    return in;
}

int pk(Gate *g, int n)
{
    int i, id;
    printf("Gate ID (");
    for (i = 0; i < n; i++)
        printf("%d%s", g[i].gateID, i < n - 1 ? ", " : "");
    printf("): ");
    scanf("%d", &id);
    for (i = 0; i < n; i++)
        if (g[i].gateID == id)
            return i;
    printf("No such gate.\n");
    return -1;
}

void rpt(Gate *g, int n, int cap)
{
    Gate *cp, tm;
    int i, j, te = 0, tx = 0, in, hi = 0;

    for (i = 0; i < n; i++) {
        te += g[i].entries;
        tx += g[i].exits;
        if (g[i].entries > g[hi].entries)
            hi = i;
    }
    in = te - tx;

    printf("\n%-6s %-8s %8s %8s %10s\n", "Gate", "Status", "Entries", "Exits", "Share (%)");
    printf("------------------------------------------\n");
    for (i = 0; i < n; i++)
        printf("%-6d %-8s %8d %8d %10.2f\n", g[i].gateID, g[i].isOpen ? "Open" : "Closed", g[i].entries,
               g[i].exits, te > 0 ? g[i].entries * 100.0 / te : 0.0);

    printf("\nTotal attendees  : %d\n", te);
    printf("Total exits      : %d\n", tx);
    printf("Currently inside : %d / %d (%.1f%% of capacity)\n", in, cap, in * 100.0 / cap);
    if (te > 0)
        printf("Busiest gate     : Gate %d (%d entries)\n", g[hi].gateID, g[hi].entries);
    else
        printf("Busiest gate     : none yet\n");

    cp = malloc(n * sizeof(Gate));
    if (cp == NULL)
        return;
    for (i = 0; i < n; i++)
        cp[i] = g[i];
    for (i = 0; i < n - 1; i++)
        for (j = 0; j < n - 1 - i; j++)
            if (cp[j].entries < cp[j + 1].entries) {
                tm = cp[j];
                cp[j] = cp[j + 1];
                cp[j + 1] = tm;
            }
    printf("\nGates by attendance (highest first):\n");
    for (i = 0; i < n; i++)
        printf("  %d. Gate %d - %d entries\n", i + 1, cp[i].gateID, cp[i].entries);
    free(cp);
}

int main()
{
    Gate *g, *t;
    int n, cap, op, i, k, ix, in;

    do {
        printf("Enter venue maximum capacity: ");
        scanf("%d", &cap);
    } while (cap < 1);
    do {
        printf("Enter number of initial gates: ");
        scanf("%d", &n);
    } while (n < 1);

    g = malloc(n * sizeof(Gate));
    if (g == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }
    for (i = 0; i < n; i++) {
        g[i].gateID = i + 1;
        g[i].entries = 0;
        g[i].exits = 0;
        g[i].isOpen = 1;
    }

    do {
        printf("\n===== ATTENDANCE COUNTER =====\n");
        printf("Inside now: %d / %d\n", ins(g, n), cap);
        printf("1. Open new gates\n");
        printf("2. Record entry\n");
        printf("3. Record exit\n");
        printf("4. Close a gate\n");
        printf("5. Attendance report\n");
        printf("0. Exit\n");
        printf("Choice: ");
        scanf("%d", &op);

        switch (op) {
        case 1:
            printf("How many gates to open? ");
            scanf("%d", &k);
            if (k < 1)
                break;
            t = realloc(g, (n + k) * sizeof(Gate));
            if (t == NULL) {
                printf("Memory allocation failed.\n");
                break;
            }
            g = t;
            for (i = n; i < n + k; i++) {
                g[i].gateID = g[i - 1].gateID + 1;
                g[i].entries = 0;
                g[i].exits = 0;
                g[i].isOpen = 1;
                printf("Gate %d opened.\n", g[i].gateID);
            }
            n += k;
            break;
        case 2:
            ix = pk(g, n);
            if (ix == -1)
                break;
            if (!g[ix].isOpen) {
                printf("Rejected: Gate %d is closed for entries.\n", g[ix].gateID);
                break;
            }
            printf("Number of people entering: ");
            scanf("%d", &k);
            if (k < 1) {
                printf("Invalid number.\n");
                break;
            }
            in = ins(g, n);
            if (in + k > cap) {
                printf("Rejected: would exceed capacity (%d inside, only %d places left).\n", in, cap - in);
                break;
            }
            g[ix].entries += k;
            in += k;
            printf("Recorded %d entries at Gate %d. Inside now: %d\n", k, g[ix].gateID, in);
            if (in * 10 >= cap * 9)
                printf("WARNING: venue is at %.1f%% of maximum capacity!\n", in * 100.0 / cap);
            break;
        case 3:
            ix = pk(g, n);
            if (ix == -1)
                break;
            printf("Number of people leaving: ");
            scanf("%d", &k);
            if (k < 1) {
                printf("Invalid number.\n");
                break;
            }
            in = ins(g, n);
            if (k > in) {
                printf("Rejected: only %d people are inside.\n", in);
                break;
            }
            g[ix].exits += k;
            printf("Recorded %d exits at Gate %d. Inside now: %d\n", k, g[ix].gateID, in - k);
            break;
        case 4:
            ix = pk(g, n);
            if (ix == -1)
                break;
            if (!g[ix].isOpen)
                printf("Gate %d is already closed.\n", g[ix].gateID);
            else {
                g[ix].isOpen = 0;
                printf("Gate %d closed. It will still appear in reports.\n", g[ix].gateID);
            }
            break;
        case 5:
            rpt(g, n, cap);
            break;
        case 0:
            rpt(g, n, cap);
            break;
        default:
            printf("Invalid choice.\n");
        }
    } while (op != 0);

    free(g);
    return 0;
}
