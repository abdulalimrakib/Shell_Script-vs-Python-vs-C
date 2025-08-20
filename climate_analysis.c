#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LINE 2048
#define MAX_RECORDS 200000

char *records[MAX_RECORDS]; // Array to store each line of CSV
int recordCount = 0;

// ==================== CSV Loading ====================
/**
 * Load all CSV lines into memory (skip header)
 */
void loadCSV(FILE *file)
{
    char line[MAX_LINE];

    // Skip header
    fgets(line, sizeof(line), file);

    while (fgets(line, sizeof(line), file))
    {
        records[recordCount] = strdup(line); // Allocate memory for the line
        recordCount++;
    }
}

// ==================== Helper Functions ====================
/**
 * Extract GDP (7th column) from a CSV line
 */
double getGDP(const char *line)
{
    char temp[MAX_LINE];
    strcpy(temp, line);

    char *token;
    int column = 1;
    token = strtok(temp, ",");
    while (token != NULL)
    {
        if (column == 7)
            return atof(token);
        token = strtok(NULL, ",");
        column++;
    }
    return 0.0;
}

/**
 * Extract CO2 (4th column) from a CSV line
 */
double getCO2(const char *line)
{
    char temp[MAX_LINE];
    strcpy(temp, line);

    char *token;
    int column = 1;
    token = strtok(temp, ",");
    while (token != NULL)
    {
        if (column == 4)
            return atof(token);
        token = strtok(NULL, ",");
        column++;
    }
    return 0.0;
}

/**
 * Extract Year (2nd column) from a CSV line
 */
int getYear(const char *line)
{
    char temp[MAX_LINE];
    strcpy(temp, line);

    char *token;
    int column = 1;
    token = strtok(temp, ",");
    while (token != NULL)
    {
        if (column == 2)
            return atoi(token);
        token = strtok(NULL, ",");
        column++;
    }
    return 0;
}

// ==================== Country Search ====================
/**
 * Search and print all records for a specific country
 */
void searchByCountry(FILE *file, const char *country)
{
    char line[MAX_LINE];
    int found = 0;

    fseek(file, 0, SEEK_SET);        // Reset file pointer
    fgets(line, sizeof(line), file); // Skip header

    while (fgets(line, sizeof(line), file))
    {
        if (strstr(line, country) != NULL)
        {
            printf("%s", line);
            found = 1;
        }
    }

    if (!found)
    {
        printf("No data found for country: %s\n", country);
    }
}

// ==================== GDP Calculations ====================
/**
 * Calculate total GDP from the CSV file
 */
double calculateTotalGDP(FILE *file)
{
    char line[MAX_LINE];
    double totalGDP = 0.0;

    fseek(file, 0, SEEK_SET);
    fgets(line, sizeof(line), file); // Skip header

    while (fgets(line, sizeof(line), file))
    {
        char *token;
        int column = 1;
        double gdp = 0.0;

        token = strtok(line, ",");
        while (token != NULL)
        {
            if (column == 7)
            {
                gdp = atof(token);
                totalGDP += gdp;
                break;
            }
            token = strtok(NULL, ",");
            column++;
        }
    }

    return totalGDP;
}

/**
 * Calculate average GDP from the CSV file
 */
double calculateAverageGDP(FILE *file)
{
    char line[MAX_LINE];
    double totalGDP = 0.0;
    int count = 0;

    fseek(file, 0, SEEK_SET);
    fgets(line, sizeof(line), file); // Skip header

    while (fgets(line, sizeof(line), file))
    {
        char *token;
        int column = 1;
        double gdp = 0.0;

        token = strtok(line, ",");
        while (token != NULL)
        {
            if (column == 7)
            {
                gdp = atof(token);
                totalGDP += gdp;
                count++;
                break;
            }
            token = strtok(NULL, ",");
            column++;
        }
    }

    if (count == 0)
        return 0.0;
    return totalGDP / count;
}

// ==================== Sorting by GDP ====================
/**
 * Comparator for qsort to sort by GDP ascending
 */
int compareGDPAsc(const void *a, const void *b)
{
    char **lineA = (char **)a;
    char **lineB = (char **)b;

    double gdpA = getGDP(*lineA);
    double gdpB = getGDP(*lineB);

    if (gdpA < gdpB)
        return -1;
    else if (gdpA > gdpB)
        return 1;
    else
        return 0;
}

/**
 * Sort all records by GDP in ascending order and print
 */
void sort_by_gdp_ascending()
{
    qsort(records, recordCount, sizeof(char *), compareGDPAsc);
    printf("\nData sorted by GDP (ascending):\n");
    for (int i = 0; i < recordCount; i++)
    {
        printf("%s", records[i]);
    }
}

// ==================== Year Range Search ====================
/**
 * Search and print all records between year1 and year2 (inclusive)
 */
void search_by_range(int year1, int year2)
{
    int found = 0;
    printf("\nData between years %d and %d:\n", year1, year2);
    for (int i = 0; i < recordCount; i++)
    {
        int year = getYear(records[i]);
        if (year >= year1 && year <= year2)
        {
            printf("%s", records[i]);
            found = 1;
        }
    }
    if (!found)
    {
        printf("No data found in the range %d-%d\n", year1, year2);
    }
}

// ==================== Top CO2 Emitters ====================
/**
 * Comparator for qsort to sort CO2 descending
 */
int compareCO2Desc(const void *a, const void *b)
{
    char **lineA = (char **)a;
    char **lineB = (char **)b;
    double co2A = getCO2(*lineA);
    double co2B = getCO2(*lineB);

    if (co2A < co2B)
        return 1;
    else if (co2A > co2B)
        return -1;
    else
        return 0;
}

/**
 * Print top N CO2 emitters for a specific year
 */
void topCO2Emitters(int year, int topN)
{
    char *yearRecords[MAX_RECORDS];
    int count = 0;

    // Filter records for the given year
    for (int i = 0; i < recordCount; i++)
    {
        if (getYear(records[i]) == year)
        {
            yearRecords[count++] = records[i];
        }
    }

    if (count == 0)
    {
        printf("\nNo records found for year %d\n", year);
        return;
    }

    // Sort the year's records by CO2 descending
    qsort(yearRecords, count, sizeof(char *), compareCO2Desc);

    printf("\nTop %d CO2 emitters in %d:\n", topN, year);
    for (int i = 0; i < topN && i < count; i++)
    {
        printf("%s", yearRecords[i]);
    }
}

// Example: timing wrapper function
double getMilliseconds(clock_t start, clock_t end)
{
    return ((double)(end - start) * 1000.0) / CLOCKS_PER_SEC;
}

// ==================== Main Function ====================
int main()
{
    FILE *file;
    char filename[] = "./dataset.csv"; // CSV file path
    char country[100];
    int yearStart, yearEnd, year;

    // Open CSV file
    file = fopen(filename, "r");
    if (!file)
    {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    clock_t start, end;

    // ---------------- Load CSV ----------------
    start = clock();
    loadCSV(file);
    end = clock();
    printf("CSV loaded for C: %.2f ms\n", getMilliseconds(start, end));
    printf("Press Enter to continue...\n");
    getchar();

    // ---------------- Search by Country ----------------
    printf("Enter country name to search: ");
    scanf("%s", country);
    start = clock();
    searchByCountry(file, country);
    end = clock();
    printf("Search by country for C: %.2f ms\n", getMilliseconds(start, end));
    printf("Press Enter to continue...\n");
    getchar();

    // ---------------- Total GDP ----------------
    start = clock();
    double totalGDP = calculateTotalGDP(file);
    end = clock();
    printf("Total GDP for C: %.2lf (computed in %.2f ms)\n", totalGDP, getMilliseconds(start, end));
    printf("Press Enter to continue...\n");
    getchar();

    // ---------------- Average GDP ----------------
    start = clock();
    double avgGDP = calculateAverageGDP(file);
    end = clock();
    printf("Average GDP for C: %.2lf (computed in %.2f ms)\n", avgGDP, getMilliseconds(start, end));
    printf("Press Enter to continue...\n");
    getchar();

    // ---------------- Sort by GDP ----------------
    start = clock();
    sort_by_gdp_ascending();
    end = clock();
    printf("Sorting by GDP for C: %.2f ms\n", getMilliseconds(start, end));
    printf("Press Enter to continue...\n");
    getchar();

    // ---------------- Year Range Search ----------------
    printf("\nEnter year range to search (start end): ");
    scanf("%d %d", &yearStart, &yearEnd);
    start = clock();
    search_by_range(yearStart, yearEnd);
    end = clock();
    printf("Search by year range for C: %.2f ms\n", getMilliseconds(start, end));
    printf("Press Enter to continue...\n");
    getchar();

    // ---------------- Top CO2 Emitters ----------------
    printf("\nEnter year to find top CO2 emitters: ");
    scanf("%d", &year);
    start = clock();
    topCO2Emitters(year, 10); // top 10 CO2 emitters
    end = clock();
    printf("Top CO2 emitters for C: %.2f ms\n", getMilliseconds(start, end));

    // ---------------- Free Memory ----------------
    for (int i = 0; i < recordCount; i++)
    {
        free(records[i]);
    }

    fclose(file);
    return 0;
}
