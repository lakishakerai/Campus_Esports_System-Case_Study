
#include <stdio.h>

int calculateTotal(int score[5][3], int playerIndex)
{
    int total = 0;
    int matchIndex;

    for(matchIndex = 0; matchIndex < 3; matchIndex++)
    {
        total = total + score[playerIndex][matchIndex];
    }

    return total;
}

float calculateAverage(int total)
{
    float average;
    average = total / 3.0;
    return average;
}

int calculateTier(float average)
{
    if(average < 40)
        return 1;
    else if(average < 60)
        return 2;
    else if(average < 75)
        return 3;
    else
        return 4;
}

int main()
{
    char name[5][20];
    int score[5][3];

    int i, j;
    int total = 0;
    int choice;
    int highestTotal = -1;
    int mvpPlayer = 0;
    int id, found;
    float average;
    int tier;

    do
    {
        printf("\n1. Enter Scores");
        printf("\n2. Show Leaderboard");
        printf("\n3. Match Averages");
        printf("\n4. Search Player");
        printf("\n5. Exit");

        printf("\nEnter Choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                for(i = 0; i < 5; i++)
                {
                    printf("\nEnter Player Name: ");
                    scanf("%s", name[i]);

                    for(j = 0; j < 3; j++)
                    {
                        do
                        {
                            printf("Enter Match %d Score: ", j + 1);
                            scanf("%d", &score[i][j]);

                            if(score[i][j] < 0 || score[i][j] > 100)
                                printf("Enter score between 0 and 100\n");

                        } while(score[i][j] < 0 || score[i][j] > 100);
                    }
                }
                break;

            case 2:
                highestTotal = -1;
                mvpPlayer = 0;

                for(i = 0; i < 5; i++)
                {
                    total = calculateTotal(score, i);
                    average = calculateAverage(total);
                    tier = calculateTier(average);

                    if(total > highestTotal)
                    {
                        highestTotal = total;
                        mvpPlayer = i + 1;
                    }

                    printf("\nPlayer ID: %d", i + 1);
                    printf("\nName: %s", name[i]);

                    for(j = 0; j < 3; j++)
                    {
                        printf("\nMatch %d Score: %d", j + 1, score[i][j]);
                    }

                    printf("\nTotal: %d", total);
                    printf("\nAverage: %.2f", average);

                    if(tier == 1)
                    {
                        printf("\nTier: Eliminated");
                    }
                    else if(tier == 2)
                    {
                        printf("\nTier: Silver");
                    }
                    else if(tier == 3)
                    {
                        printf("\nTier: Gold");
                    }
                    else
                    {
                       printf("\nTier: Diamond");
                    }
                    
                    printf("\nGamer Tag: %s_cc26", name[i]);
                    printf("\n");
                }

                printf("\nMVP Player ID: %d", mvpPlayer);
                printf("\nMVP Name: %s", name[mvpPlayer - 1]);
                printf("\nMVP Total: %d", highestTotal);
                break;

            case 3:
                for(j = 0; j < 3; j++)
                {
                    total = 0;

                    for(i = 0; i < 5; i++)
                    {
                        total = total + score[i][j];
                    }

                    printf("\nMatch %d Average = %.2f",
                           j + 1, (float)total / 5);
                }
                break;

            case 4:
                printf("\nEnter Player ID: ");
                scanf("%d", &id);

                found = 0;

                for(i = 0; i < 5; i++)
                {
                    if(id == i + 1)
                    {
                        total = calculateTotal(score, i);
                        average = calculateAverage(total);
                        tier = calculateTier(average);

                        printf("\nPlayer ID: %d", i + 1);
                        printf("\nName: %s", name[i]);

                        for(j = 0; j < 3; j++)
                        {
                            printf("\nMatch %d Score: %d",
                                   j + 1, score[i][j]);
                        }

                        printf("\nTotal: %d", total);
                        printf("\nAverage: %.2f", average);

                        if(tier == 1)
                            printf("\nTier: Eliminated");
                        else if(tier == 2)
                            printf("\nTier: Silver");
                        else if(tier == 3)
                            printf("\nTier: Gold");
                        else
                            printf("\nTier: Diamond");

                        printf("\nGamer Tag: %s_cc26", name[i]);

                        found = 1;
                        break;
                    }
                }

                if(found == 0)
                    printf("\nNo player found.");

                break;

            case 5:
                printf("\nThank You!");
                break;

            default:
                printf("\nInvalid Choice");
        }

    } while(choice != 5);

    return 0;
}
