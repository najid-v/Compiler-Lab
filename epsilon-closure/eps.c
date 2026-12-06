#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    int n, i, j, k, end, added;
    char state[10][20];
    char temp[10][20];
    char state1[20], state2[20], input;

    FILE *fd;

    printf("Enter the number of states: ");
    scanf("%d", &n);

    if (n < 1 || n > 10)
    {
        printf("Invalid number of states!\n");
        return 1;
    }

    printf("Enter the states:\n");

    for (i = 0; i < n; i++)
    {
        scanf("%19s", state[i]);
    }

    fd = fopen("input.txt", "r");

    if (fd == NULL)
    {
        printf("File not found!\n");
        return 1;
    }

    for (i = 0; i < n; i++)
    {
        end = 1;
        strcpy(temp[0], state[i]);

        do
        {
            added = 0;
            rewind(fd);

            while (fscanf(fd, "%19s %c %19s",
                          state1, &input, state2) == 3)
            {
                if (input == 'e')
                {
                    for (j = 0; j < end; j++)
                    {
                        if (strcmp(temp[j], state1) == 0)
                        {
                            int found = 0;

                            for (k = 0; k < end; k++)
                            {
                                if (strcmp(temp[k], state2) == 0)
                                {
                                    found = 1;
                                    break;
                                }
                            }

                            if (!found && end < 10)
                            {
                                strcpy(temp[end++], state2);
                                added = 1;
                            }

                            break;
                        }
                    }
                }
            }

        } while (added);

        printf("\ne closure of states of %s: ", state[i]);

        for (k = 0; k < end; k++)
        {
            printf("%s ", temp[k]);
        }
    }

    fclose(fd);

    return 0;
}