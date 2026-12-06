
#include <stdio.h>
#include <string.h>

char a[100], stk[100], act[30];
int i, j, c = 0;

void check(char lookahead)
{
    int z, changed;

    do
    {
        changed = 0;

        // Reduce id to E
        if (j >= 0 && stk[j] == 'i')
        {
            stk[j] = 'E';
            strcpy(act, "REDUCE TO E");
            printf("\n$%s\t%s\t%s", stk, a, act);
            changed = 1;
        }

        // Reduce (E) to E
        else if (j >= 2 &&
                 stk[j - 2] == '(' &&
                 stk[j - 1] == 'E' &&
                 stk[j] == ')')
        {
            stk[j - 2] = 'E';
            j -= 2;
            stk[j + 1] = '\0';
            strcpy(act, "REDUCE TO E");
            printf("\n$%s\t%s\t%s", stk, a, act);
            changed = 1;
        }

        // Reduce E*E to E
        else if (j >= 2 &&
                 stk[j - 2] == 'E' &&
                 stk[j - 1] == '*' &&
                 stk[j] == 'E')
        {
            stk[j - 2] = 'E';
            j -= 2;
            stk[j + 1] = '\0';
            strcpy(act, "REDUCE TO E");
            printf("\n$%s\t%s\t%s", stk, a, act);
            changed = 1;
        }

        // Reduce E+E to E
        else if (j >= 2 &&
                 stk[j - 2] == 'E' &&
                 stk[j - 1] == '+' &&
                 stk[j] == 'E' &&
                 lookahead != '*')
        {
            stk[j - 2] = 'E';
            j -= 2;
            stk[j + 1] = '\0';
            strcpy(act, "REDUCE TO E");
            printf("\n$%s\t%s\t%s", stk, a, act);
            changed = 1;
        }

    } while (changed);
}

int main()
{
    printf("GRAMMAR is E->E+E\n");
    printf("           E->E*E\n");
    printf("           E->(E)\n");
    printf("           E->id\n");

    printf("Enter input string:\n");
    scanf("%s", a);

    c = strlen(a);
    stk[0] = '\0';
    j = -1;

    strcpy(act, "SHIFT->");

    printf("\nstack\tinput\taction");

    for (i = 0; i < c;)
    {
        char symbol;

        if (a[i] == 'i' && a[i + 1] == 'd')
        {
            symbol = 'i';
            i += 2;
        }
        else if (a[i] == '+' || a[i] == '*' ||
                 a[i] == '(' || a[i] == ')')
        {
            symbol = a[i];
            i++;
        }
        else
        {
            printf("\nInvalid symbol encountered: %c", a[i]);
            printf("\nREJECTED\n");
            return 0;
        }

        stk[++j] = symbol;
        stk[j + 1] = '\0';

        printf("\n$%s\t%s\t%s", stk, a + i, act);

        check(i < c ? a[i] : '$');
    }

    check('$');

    printf("\n");

    if (strcmp(stk, "E") == 0)
    {
        printf("\nExpression is ACCEPTED.\n");
    }
    else
    {
        printf("\nExpression is REJECTED.\n");
    }

    return 0;
}