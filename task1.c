#include <stdio.h>

typedef struct {
    char customerName[30];
    int cardNumber;
    int cupsBought;
    float totalSpent;
} LoyaltyCard;

void printCard(LoyaltyCard c)
{
    printf("============================\n");
    printf("   BREW HAVEN LOYALTY CARD\n");
    printf("============================\n");
    printf("Name   : %s\n", c.customerName);
    printf("Card # : %d\n", c.cardNumber);
    printf("Cups   : %d\n", c.cupsBought);
    printf("Spent  : Rs. %.2f\n", c.totalSpent);
    printf("============================\n");
}

void addCups(LoyaltyCard *c, int cups, float pricePerCup)
{
    c->cupsBought += cups;
    c->totalSpent += cups * pricePerCup;
}

int main()
{
    LoyaltyCard c1, c2;
    LoyaltyCard *cp[2] = {&c1, &c2};
    int i, k, gv;
    float pr, av;

    for (i = 0; i < 2; i++) {
        printf("\nEnter details for card %d\n", i + 1);
        printf("Customer name: ");
        scanf(" %29[^\n]", cp[i]->customerName);
        printf("Card number: ");
        scanf("%d", &cp[i]->cardNumber);
        do {
            printf("Cups bought: ");
            scanf("%d", &cp[i]->cupsBought);
        } while (cp[i]->cupsBought < 0);
        do {
            printf("Total spent (Rs.): ");
            scanf("%f", &cp[i]->totalSpent);
        } while (cp[i]->totalSpent < 0);
    }

    printf("\n");
    if (c1.cupsBought > c2.cupsBought)
        printf("%s has bought more cups (%d vs %d).\n", c1.customerName, c1.cupsBought, c2.cupsBought);
    else if (c2.cupsBought > c1.cupsBought)
        printf("%s has bought more cups (%d vs %d).\n", c2.customerName, c2.cupsBought, c1.cupsBought);
    else
        printf("Both customers have bought the same number of cups (%d).\n", c1.cupsBought);

    printf("\n");
    printCard(c1);
    printf("\n");
    printCard(c2);

    printf("\n");
    for (i = 0; i < 2; i++) {
        if (cp[i]->cupsBought > 0) {
            av = cp[i]->totalSpent / cp[i]->cupsBought;
            printf("Average spent per cup by %s: Rs. %.2f\n", cp[i]->customerName, av);
        } else {
            printf("%s has not bought any cups yet.\n", cp[i]->customerName);
        }
    }

    printf("\n");
    for (i = 0; i < 2; i++) {
        printf("%s's tier: ", cp[i]->customerName);
        switch (cp[i]->cupsBought / 5) {
        case 0:
        case 1:
            printf("Bronze\n");
            break;
        case 2:
        case 3:
        case 4:
            printf("Silver\n");
            break;
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            printf("Gold\n");
            break;
        default:
            printf("Platinum\n");
        }
    }

    for (i = 0; i < 2; i++) {
        printf("\nAdd cups for %s\n", cp[i]->customerName);
        do {
            printf("Cups to add: ");
            scanf("%d", &k);
        } while (k < 0);
        do {
            printf("Price per cup (Rs.): ");
            scanf("%f", &pr);
        } while (pr < 0);
        addCups(cp[i], k, pr);
    }

    printf("\n");
    for (i = 0; i < 2; i++) {
        gv = 0;
        while (cp[i]->cupsBought / 10 > gv) {
            cp[i]->cupsBought++;
            gv++;
        }
        printf("%s received %d free bonus cup(s).\n", cp[i]->customerName, gv);
    }

    printf("\nCards after bonus update:\n\n");
    printCard(c1);
    printf("\n");
    printCard(c2);

    return 0;
}
