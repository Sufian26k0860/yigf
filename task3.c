#include <stdio.h>
#include <ctype.h>

#define MX 50

typedef struct {
    char name[30];
    char classType;
    int health;
    int attack;
    int defense;
    int speed;
    float powerScore;
} Character;

const char *cn(char t)
{
    if (t == 'W')
        return "Warrior";
    if (t == 'M')
        return "Mage";
    return "Archer";
}

void br(int v, int mx)
{
    int i, fl = v * 20 / mx;
    printf("[");
    for (i = 0; i < 20; i++)
        printf(i < fl ? "#" : " ");
    printf("]");
}

void printRoster(Character *arr, int n)
{
    int i;
    printf("\n%-4s %-20s %-8s %6s %5s %5s %5s %12s\n", "No", "Name", "Class", "HP", "ATK", "DEF", "SPD", "Power Score");
    printf("------------------------------------------------------------------------\n");
    for (i = 0; i < n; i++)
        printf("%-4d %-20s %-8s %6d %5d %5d %5d %12.2f\n", i + 1, arr[i].name, cn(arr[i].classType),
               arr[i].health, arr[i].attack, arr[i].defense, arr[i].speed, arr[i].powerScore);
}

void printCharacterCard(Character *c)
{
    printf("\n  ======================================\n");
    printf("          *** CHARACTER CARD ***\n");
    printf("  ======================================\n");
    printf("   Name  : %s\n", c->name);
    printf("   Class : %s\n", cn(c->classType));
    printf("  --------------------------------------\n");
    printf("   HP  %5d ", c->health);
    br(c->health, 1000);
    printf("\n   ATK %5d ", c->attack);
    br(c->attack, 100);
    printf("\n   DEF %5d ", c->defense);
    br(c->defense, 100);
    printf("\n   SPD %5d ", c->speed);
    br(c->speed, 100);
    printf("\n  --------------------------------------\n");
    printf("   POWER SCORE : %.2f\n", c->powerScore);
    printf("  ======================================\n");
}

int main()
{
    Character ch[MX];
    int n, i, j, k, dp, bi, wc = 0, mc = 0, ac = 0, op = 0;

    do {
        printf("Enter number of characters (1-%d): ", MX);
        scanf("%d", &n);
    } while (n < 1 || n > MX);

    for (i = 0; i < n; i++) {
        printf("\nCharacter %d\n", i + 1);
        do {
            printf("Name: ");
            scanf(" %29[^\n]", ch[i].name);
            dp = 0;
            for (j = 0; j < i && !dp; j++) {
                k = 0;
                while (ch[i].name[k] != '\0' &&
                       tolower((unsigned char)ch[i].name[k]) == tolower((unsigned char)ch[j].name[k]))
                    k++;
                if (ch[i].name[k] == '\0' && ch[j].name[k] == '\0')
                    dp = 1;
            }
            if (dp)
                printf("Name already taken, enter a different name.\n");
        } while (dp);

        do {
            printf("Class (W = Warrior, M = Mage, A = Archer): ");
            scanf(" %c", &ch[i].classType);
            ch[i].classType = toupper(ch[i].classType);
        } while (ch[i].classType != 'W' && ch[i].classType != 'M' && ch[i].classType != 'A');

        printf("Health (100-1000): ");
        scanf("%d", &ch[i].health);
        while (ch[i].health < 100 || ch[i].health > 1000) {
            printf("Invalid. Health must be 100-1000: ");
            scanf("%d", &ch[i].health);
        }
        printf("Attack (10-100): ");
        scanf("%d", &ch[i].attack);
        while (ch[i].attack < 10 || ch[i].attack > 100) {
            printf("Invalid. Attack must be 10-100: ");
            scanf("%d", &ch[i].attack);
        }
        printf("Defense (10-100): ");
        scanf("%d", &ch[i].defense);
        while (ch[i].defense < 10 || ch[i].defense > 100) {
            printf("Invalid. Defense must be 10-100: ");
            scanf("%d", &ch[i].defense);
        }
        printf("Speed (10-100): ");
        scanf("%d", &ch[i].speed);
        while (ch[i].speed < 10 || ch[i].speed > 100) {
            printf("Invalid. Speed must be 10-100: ");
            scanf("%d", &ch[i].speed);
        }
    }

    for (i = 0; i < n; i++)
        ch[i].powerScore = ch[i].health * 0.3f + ch[i].attack * 0.3f + ch[i].defense * 0.2f + ch[i].speed * 0.2f;

    bi = 0;
    i = 1;
    while (i < n) {
        if (ch[i].powerScore > ch[bi].powerScore)
            bi = i;
        i++;
    }
    printf("\nHighest power score: %s (%.2f)\n", ch[bi].name, ch[bi].powerScore);

    for (i = 0; i < n; i++) {
        if (ch[i].classType == 'W')
            wc++;
        else if (ch[i].classType == 'M')
            mc++;
        else
            ac++;
    }
    printf("\nWarriors: %d\nMages   : %d\nArchers : %d\n\n", wc, mc, ac);

    for (i = 0; i < n; i++) {
        if (ch[i].powerScore > 700 && ch[i].attack > 80) {
            printf("WARNING: %s is overpowered (Power %.2f, Attack %d)\n", ch[i].name, ch[i].powerScore, ch[i].attack);
            op++;
        }
    }
    if (op == 0)
        printf("No overpowered characters found.\n");

    printRoster(ch, n);
    printCharacterCard(&ch[bi]);

    return 0;
}
