#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <errno.h>

#define MAX_DAYS 366
#define DATA_FILE "bd2/data/weather.txt"

typedef struct
{
    char date[11];
    double celsius;
    double wind;
    char note[81];
} Weather;

void showMenu(void);
void addDay(Weather days[], int *count);
void clearInput(void);
void showAllDays(Weather days[], int count);
void searchByDate(Weather days[], int count);
void sortByTemperature(Weather days[], int count);
void showColdestDays(Weather days[], int count);
double monthlySum(Weather days[], int count, char month[], int *matched);
void monthlyAverage(Weather days[], int count);
void saveData(Weather days[], int count);
int loadData(Weather days[]);
int isValidDate(char date[]);
void printTemperature(double celsius);
int readLine(char text[], int size);
int readNumber(double *value);
int readChoice(void);

int main(void)
{
    int choice;
    Weather days[MAX_DAYS];
    int count = loadData(days);
    do
    {
        showMenu();
        printf("Choose [0-7]: ");

        choice = readChoice();

        switch (choice)
        {
            case 1: addDay(days, &count); break;
            case 2: showAllDays(days, count); break;
            case 3: searchByDate(days, count); break;
            case 4: sortByTemperature(days, count); break;
            case 5: showColdestDays(days, count); break;
            case 6: monthlyAverage(days, count); break;
            case 7: saveData(days, count); break;
            case 0:
                saveData(days, count);
                printf("Goodbye!\n");
                break;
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

void clearInput(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) { }
}

void addDay(Weather days[], int *count)
{
    Weather item;
    int i;
    char date[12];
    char note[82];

    if (*count >= MAX_DAYS)
    {
        printf("Diary is full!\n");
        return;
    }

    printf("Enter date (YYYY-MM-DD): ");
    if (!readLine(date, sizeof(date)) || !isValidDate(date))
    {
        printf("Invalid date!\n");
        return;
    }

    for (i = 0; i < *count; i++)
    {
        if (strcmp(days[i].date, date) == 0)
        {
            printf("Date already exists!\n");
            return;
        }
    }

    strcpy(item.date, date);

    printf("Enter temperature (C): ");
    if (!readNumber(&item.celsius) ||
        !(item.celsius >= -60 && item.celsius <= 20))
    {
        printf("Invalid temperature!\n");
        return;
    }

    printf("Enter wind speed (m/s): ");
    if (!readNumber(&item.wind) ||
        !(item.wind >= 0 && item.wind <= 100))
    {
        printf("Invalid wind speed!\n");
        return;
    }

    printf("Enter note: ");
    if (!readLine(note, sizeof(note)) || strlen(note) > 80)
    {
        printf("Invalid note!\n");
        return;
    }

    i = 0;
    while (isspace((unsigned char)note[i]))
        i++;

    if (note[i] == '\0')
    {
        printf("Invalid note!\n");
        return;
    }

    strcpy(item.note, note + i);
    days[*count] = item;
    (*count)++;

    printf("Record added successfully!\n");
    printf("Total records: %d\n", *count);
}

void showAllDays(Weather days[], int count)
{
    int i;

    if (count == 0)
    {
        printf("No records found!\n");
        return;
    }

    printf("\n=== ALL WEATHER RECORDS ===\n");

    for (i = 0; i < count; i++)
    {
        printf("\nRecord %d\n", i + 1);
        printf("Date: %s\n", days[i].date);
        printTemperature(days[i].celsius);
        printf("Wind speed: %.1f m/s\n", days[i].wind);
        printf("Note: %s\n", days[i].note);
    }
}

void searchByDate(Weather days[], int count)
{
    char date[12];
    int i;

    if (count == 0)
    {
        printf("No records found!\n");
        return;
    }

    printf("Enter date to search (YYYY-MM-DD): ");
    if (!readLine(date, sizeof(date)) || !isValidDate(date))
    {
        printf("Invalid date!\n");
        return;
    }

    for (i = 0; i < count; i++)
    {
        if (strcmp(days[i].date, date) == 0)
        {
            printf("\nRecord found!\n");
            printf("Date: %s\n", days[i].date);
            printTemperature(days[i].celsius);
            printf("Wind speed: %.1f m/s\n", days[i].wind);
            printf("Note: %s\n", days[i].note);
            return;
        }
    }

    printf("Date not found!\n");
}

void sortByTemperature(Weather days[], int count)
{
    int i, j;
    Weather temp;

    if (count == 0)
    {
        printf("No records found!\n");
        return;
    }

    for (i = 0; i < count - 1; i++)
    {
        for (j = 0; j < count - i - 1; j++)
        {
            if (days[j].celsius > days[j + 1].celsius)
            {
                temp = days[j];
                days[j] = days[j + 1];
                days[j + 1] = temp;
            }
        }
    }

    printf("Sorted from coldest to warmest!\n");
    showAllDays(days, count);
}

void showColdestDays(Weather days[], int count)
{
    int i, j, minIndex;
    int used[MAX_DAYS] = {0};

    if (count == 0)
    {
        printf("No records found!\n");
        return;
    }

    printf("\n=== TOP 3 COLDEST DAYS ===\n");

    for (i = 0; i < 3 && i < count; i++)
    {
        minIndex = -1;

        for (j = 0; j < count; j++)
        {
            if (used[j] == 0)
            {
                if (minIndex == -1 ||
                    days[j].celsius < days[minIndex].celsius)
                {
                    minIndex = j;
                }
            }
        }

        used[minIndex] = 1;

        printf("\n%d. Date: %s\n", i + 1, days[minIndex].date);
        printTemperature(days[minIndex].celsius);
        printf("Wind speed: %.1f m/s\n", days[minIndex].wind);
        printf("Note: %s\n", days[minIndex].note);
    }
}

double monthlySum(Weather days[], int count, char month[], int *matched)
{
    if (count == 0)
        return 0;

    if (strncmp(days[count - 1].date, month, 7) == 0)
    {
        (*matched)++;
        return days[count - 1].celsius +
               monthlySum(days, count - 1, month, matched);
    }

    return monthlySum(days, count - 1, month, matched);
}

void monthlyAverage(Weather days[], int count)
{
    char month[9];
    char date[11];
    int matched = 0;
    double sum, average;

    if (count == 0)
    {
        printf("No records found!\n");
        return;
    }

    printf("Enter month (YYYY-MM): ");

    if (!readLine(month, sizeof(month)) || strlen(month) != 7)
    {
        printf("Invalid month!\n");
        return;
    }

    strcpy(date, month);
    strcat(date, "-01");

    if (!isValidDate(date))
    {
        printf("Invalid month!\n");
        return;
    }

    sum = monthlySum(days, count, month, &matched);

    if (matched == 0)
    {
        printf("No records for this month!\n");
        return;
    }

    average = sum / matched;

    printf("\n=== MONTHLY AVERAGE ===\n");
    printf("Month: %s\n", month);
    printf("Total days: %d\n", matched);
    printf("Average temperature: %.1f C\n", average);
}

void saveData(Weather days[], int count)
{
    FILE *file;
    int i;

    file = fopen(DATA_FILE, "w");

    if (file == NULL)
    {
        printf("Cannot open file!\n");
        return;
    }

    for (i = 0; i < count; i++)
    {
        if (fprintf(file, "%s\t%.17g\t%.17g\t%s\n",
                    days[i].date,
                    days[i].celsius,
                    days[i].wind,
                    days[i].note) < 0)
        {
            printf("Error saving data!\n");
            fclose(file);
            return;
        }
    }

    if (fclose(file) != 0)
    {
        printf("Error closing file!\n");
        return;
    }

    printf("Data saved successfully!\n");
    printf("Saved records: %d\n", count);
}

int loadData(Weather days[])
{
    FILE *file;
    int count = 0;

    file = fopen(DATA_FILE, "r");

    if (file == NULL)
    {
        printf("No saved data found.\n");
        return 0;
    }

    while (count < MAX_DAYS &&
           fscanf(file, "%10s %lf %lf %80[^\n]",
                  days[count].date,
                  &days[count].celsius,
                  &days[count].wind,
                  days[count].note) == 4)
    {
        count++;
    }

    fclose(file);

    printf("Data loaded successfully!\n");
    printf("Loaded records: %d\n", count);

    return count;
}

int isValidDate(char date[])
{
    int year, month, day, i;
    int monthDays[12] = {31, 28, 31, 30, 31, 30,
                         31, 31, 30, 31, 30, 31};

    if (strlen(date) != 10)
        return 0;

    if (date[4] != '-' || date[7] != '-')
        return 0;

    for (i = 0; i < 10; i++)
    {
        if (i != 4 && i != 7)
        {
            if (date[i] < '0' || date[i] > '9')
                return 0;
        }
    }

    sscanf(date, "%d-%d-%d", &year, &month, &day);

    if (year < 1 || month < 1 || month > 12)
        return 0;

    if (year % 400 == 0 ||
        (year % 4 == 0 && year % 100 != 0))
    {
        monthDays[1] = 29;
    }

    if (day < 1 || day > monthDays[month - 1])
        return 0;

    return 1;
}

void printTemperature(double celsius)
{
    double fahrenheit;

    fahrenheit = celsius * 9.0 / 5.0 + 32;

    printf("Temperature: %.1f C\n", celsius);
    printf("Fahrenheit: %.1f F\n", fahrenheit);

    if (celsius >= 0)
    {
        printf("Warm - Light jacket\n");
    }
    else if (celsius >= -10)
    {
        printf("Cool - Warm jacket and hat\n");
    }
    else if (celsius >= -20)
    {
        printf("Cold - Winter jacket and gloves\n");
    }
    else if (celsius >= -30)
    {
        printf("Very cold - Layer clothes and wear warm boots\n");
    }
    else
    {
        printf("Extreme cold - Wear very warm clothes and limit time outside\n");
    }
}

int readLine(char text[], int size)
{
    char *newline;

    if (fgets(text, size, stdin) == NULL)
        return 0;

    newline = strchr(text, '\n');
    if (newline != NULL)
    {
        *newline = '\0';
        return 1;
    }

    if (!feof(stdin))
    {
        clearInput();
        return 0;
    }

    return 1;
}

int readNumber(double *value)
{
    char line[128];
    char *end;

    if (!readLine(line, sizeof(line)))
        return 0;

    errno = 0;
    *value = strtod(line, &end);

    if (end == line || errno == ERANGE)
        return 0;

    while (isspace((unsigned char)*end))
        end++;

    return *end == '\0';
}

int readChoice(void)
{
    double number;

    if (!readNumber(&number))
    {
        if (feof(stdin))
            return 0;
        return -1;
    }

    if (!(number >= 0 && number <= 7))
        return -1;

    if (number != (int)number)
        return -1;

    return (int)number;
}
