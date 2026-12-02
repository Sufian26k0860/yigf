#include <stdio.h>
#include <ctype.h>

struct Address {
    char street[40];
    char city[30];
    char postalCode[10];
};

struct TimeStamp {
    int hour;
    int minute;
    int second;
};

struct PizzaOrder {
    int orderID;
    char customerName[30];
    struct Address address;
    struct TimeStamp orderTime;
    struct TimeStamp deliveryTime;
    char pizzaSize;
    float price;
};

void swapOrders(struct PizzaOrder *a, struct PizzaOrder *b)
{
    struct PizzaOrder t;
    t = *a;
    *a = *b;
    *b = t;
}

void printComparison(struct PizzaOrder *a, struct PizzaOrder *b)
{
    char t1[12], t2[12];

    printf("\n%-15s| %-26s| %-26s\n", "Field", "Order 1", "Order 2");
    printf("---------------------------------------------------------------------\n");
    printf("%-15s| %-26d| %-26d\n", "Order ID", a->orderID, b->orderID);
    printf("%-15s| %-26s| %-26s\n", "Customer", a->customerName, b->customerName);
    printf("%-15s| %-26s| %-26s\n", "Street", a->address.street, b->address.street);
    printf("%-15s| %-26s| %-26s\n", "City", a->address.city, b->address.city);
    printf("%-15s| %-26s| %-26s\n", "Postal code", a->address.postalCode, b->address.postalCode);
    sprintf(t1, "%02d:%02d:%02d", a->orderTime.hour, a->orderTime.minute, a->orderTime.second);
    sprintf(t2, "%02d:%02d:%02d", b->orderTime.hour, b->orderTime.minute, b->orderTime.second);
    printf("%-15s| %-26s| %-26s\n", "Order time", t1, t2);
    sprintf(t1, "%02d:%02d:%02d", a->deliveryTime.hour, a->deliveryTime.minute, a->deliveryTime.second);
    sprintf(t2, "%02d:%02d:%02d", b->deliveryTime.hour, b->deliveryTime.minute, b->deliveryTime.second);
    printf("%-15s| %-26s| %-26s\n", "Delivery time", t1, t2);
    printf("%-15s| %-26c| %-26c\n", "Pizza size", a->pizzaSize, b->pizzaSize);
    printf("%-15s| %-26.2f| %-26.2f\n", "Price (Rs.)", a->price, b->price);
}

int main()
{
    struct PizzaOrder od[2];
    struct TimeStamp *tp;
    int i, k, ok, df, mn, s1, s2, hi;
    float dif;
    char *c1, *c2, *pc;

    for (i = 0; i < 2; i++) {
        printf("\nEnter details for order %d\n", i + 1);
        printf("Order ID: ");
        scanf("%d", &od[i].orderID);
        printf("Customer name: ");
        scanf(" %29[^\n]", od[i].customerName);
        printf("Street: ");
        scanf(" %39[^\n]", od[i].address.street);
        printf("City: ");
        scanf(" %29[^\n]", od[i].address.city);
        printf("Postal code: ");
        scanf(" %9s", od[i].address.postalCode);
        tp = &od[i].orderTime;
        do {
            printf("Order time (hh mm ss): ");
            scanf("%d %d %d", &tp->hour, &tp->minute, &tp->second);
            ok = tp->hour >= 0 && tp->hour <= 23 && tp->minute >= 0 && tp->minute <= 59 && tp->second >= 0 && tp->second <= 59;
            if (!ok)
                printf("Invalid time, try again.\n");
        } while (!ok);
        do {
            printf("Pizza size (S/M/L): ");
            scanf(" %c", &od[i].pizzaSize);
            od[i].pizzaSize = toupper(od[i].pizzaSize);
        } while (od[i].pizzaSize != 'S' && od[i].pizzaSize != 'M' && od[i].pizzaSize != 'L');
        do {
            printf("Price (Rs.): ");
            scanf("%f", &od[i].price);
        } while (od[i].price < 0);
        od[i].deliveryTime = od[i].orderTime;
    }

    c1 = od[0].address.city;
    c2 = od[1].address.city;
    df = 0;
    for (k = 0; c1[k] != '\0' || c2[k] != '\0'; k++) {
        df = tolower((unsigned char)c1[k]) - tolower((unsigned char)c2[k]);
        if (df != 0)
            break;
    }
    printf("\n");
    if (df < 0)
        printf("%s comes first alphabetically.\n", c1);
    else if (df > 0)
        printf("%s comes first alphabetically.\n", c2);
    else
        printf("Both cities have the same name (%s).\n", c1);

    printf("\n");
    for (i = 0; i < 2; i++) {
        pc = od[i].address.postalCode;
        ok = 1;
        k = 0;
        while (pc[k] != '\0') {
            if (!isdigit((unsigned char)pc[k]))
                ok = 0;
            k++;
        }
        if (ok)
            printf("Order %d postal code %s: Valid\n", i + 1, pc);
        else
            printf("Order %d postal code %s: Invalid\n", i + 1, pc);
    }

    s1 = od[0].orderTime.hour * 3600 + od[0].orderTime.minute * 60 + od[0].orderTime.second;
    s2 = od[1].orderTime.hour * 3600 + od[1].orderTime.minute * 60 + od[1].orderTime.second;
    if (s1 < s2)
        printf("\nOrder %d (%s) was placed earlier.\n", od[0].orderID, od[0].customerName);
    else if (s2 < s1)
        printf("\nOrder %d (%s) was placed earlier.\n", od[1].orderID, od[1].customerName);
    else
        printf("\nBoth orders were placed at the same time.\n");

    printf("\nBefore swap: Order 1 = %s, Order 2 = %s\n", od[0].customerName, od[1].customerName);
    swapOrders(&od[0], &od[1]);
    printf("After swap : Order 1 = %s, Order 2 = %s\n", od[0].customerName, od[1].customerName);

    do {
        printf("\nEnter minutes to add for delivery (1-120): ");
        scanf("%d", &mn);
        if (mn < 1 || mn > 120)
            printf("Invalid, must be between 1 and 120.\n");
    } while (mn < 1 || mn > 120);

    for (i = 0; i < 2; i++) {
        tp = &od[i].deliveryTime;
        *tp = od[i].orderTime;
        tp->minute += mn;
        while (tp->minute >= 60) {
            tp->minute -= 60;
            tp->hour += 1;
        }
        printf("Order %d delivery time: %02d:%02d:%02d", od[i].orderID, tp->hour % 24, tp->minute, tp->second);
        if (tp->hour >= 24) {
            tp->hour -= 24;
            printf("  (Next day delivery)");
        }
        printf("\n");
    }

    printComparison(&od[0], &od[1]);

    hi = 0;
    for (i = 1; i < 2; i++) {
        if (od[i].price > od[hi].price)
            hi = i;
    }
    dif = od[hi].price - od[1 - hi].price;
    if (dif == 0)
        printf("\nBoth orders have the same price (Rs. %.2f).\n", od[0].price);
    else
        printf("\nOrder %d (%s) has the higher price by Rs. %.2f\n", od[hi].orderID, od[hi].customerName, dif);

    return 0;
}
