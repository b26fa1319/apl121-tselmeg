#include <stdio.h>

void showMenu(void);

int main(void)
{
    int choice, ch;

    do
    {
        showMenu();
        printf("Choose [0-7]: ");

        if (scanf("%d", &choice) != 1)
        {
            while ((ch = getchar()) != '\n' && ch != EOF) { }
            if (ch == EOF)
                return 0;
            choice = -1;
        }

        switch (choice)
        {
            case 1: printf("Add a day selected.\n"); break;
            case 2: printf("Show all days selected.\n"); break;
            case 3: printf("Search by date selected.\n"); break;
            case 4: printf("Sort by temperature selected.\n"); break;
            case 5: printf("Show coldest days selected.\n"); break;
            case 6: printf("Monthly average selected.\n"); break;
            case 7: printf("Save data selected.\n"); break;
            case 0: printf("Goodbye!\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 0);

    return 0;
}

void showMenu(void)
{
    printf("\n=== WEATHER DIARY ===\n");
    printf("1. Add a day\n");
    printf("2. Show all days\n");
    printf("3. Search by date\n");
    printf("4. Sort by temperature\n");
    printf("5. Show coldest days\n");
    printf("6. Monthly average\n");
    printf("7. Save data\n");
    printf("0. Exit\n");
}