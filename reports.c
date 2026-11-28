
/* ==========================================
   STOCKWISE - REPORTS MANAGEMENT
   Member 4
   File: reports.c
   ========================================== */

#include <stdio.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include "stockwise.h"


/* ==========================================
   SECTION 1: DATE VALIDATION AND CONVERSION
   ========================================== */

static int convertDateToTime(const char date[], time_t *result)
{
    int year, month, day;
    int daysInMonth;
    int leapYear;
    int i;

    /* Check the YYYY-MM-DD format */

    if (strlen(date) != 10)
        return 0;

    if (date[4] != '-' || date[7] != '-')
        return 0;

    for (i = 0; i < 10; i++)
    {
        if (i == 4 || i == 7)
            continue;

        if (!isdigit((unsigned char)date[i]))
            return 0;
    }

    if (sscanf(date, "%4d-%2d-%2d", &year, &month, &day) != 3)
        return 0;

    /* Check valid month and year */

    if (year < 1900 || month < 1 || month > 12)
        return 0;

    /* Check leap year */

    leapYear = (year % 400 == 0) ||
               (year % 4 == 0 && year % 100 != 0);

    /* Find the number of days in the month */

    if (month == 2)
    {
        daysInMonth = leapYear ? 29 : 28;
    }
    else if (month == 4 || month == 6 ||
             month == 9 || month == 11)
    {
        daysInMonth = 30;
    }
    else
    {
        daysInMonth = 31;
    }

    if (day < 1 || day > daysInMonth)
        return 0;

    /* Convert the date into time_t */

    {
        struct tm dateInfo = {0};

        dateInfo.tm_year = year - 1900;
        dateInfo.tm_mon = month - 1;
        dateInfo.tm_mday = day;
        dateInfo.tm_isdst = -1;

        *result = mktime(&dateInfo);

        if (*result == (time_t)-1)
            return 0;
    }

    return 1;
}


/* ==========================================
   SECTION 2: LOW STOCK REPORT
   ========================================== */

void displayLowStockReport(const Product products[], int count)
{
    int i;
    int found = 0;

    printf("\n========== LOW STOCK REPORT ==========\n");

    if (products == NULL || count <= 0)
    {
        printf("Inventory is empty.\n");
        return;
    }

    for (i = 0; i < count; i++)
    {
        if (products[i].quantity <= products[i].minimumStock)
        {
            if (found == 0)
            {
                printf("\nID\tName\t\tQuantity\tMinimum Stock\n");
                printf("--------------------------------------------------\n");
            }

            printf("%d\t%-15s\t%d\t\t%d\n",
                   products[i].id,
                   products[i].name,
                   products[i].quantity,
                   products[i].minimumStock);

            found++;
        }
    }

    if (found == 0)
    {
        printf("No low-stock products found.\n");
    }

    printf("\nTotal low-stock products: %d\n", found);
}


/* ==========================================
   SECTION 3: EXPIRY REPORT
   ========================================== */

void displayExpiryReport(const Product products[], int count)
{
    int i;
    int found = 0;

    time_t currentTime;
    time_t todayTime;

    struct tm *currentDate;
    struct tm today;

    double seconds;
    int daysLeft;

    printf("\n========== EXPIRY REPORT ==========\n");

    if (products == NULL || count <= 0)
    {
        printf("Inventory is empty.\n");
        return;
    }

    /* Get the current system date */

    currentTime = time(NULL);

    if (currentTime == (time_t)-1)
    {
        printf("Unable to get the current date.\n");
        return;
    }

    currentDate = localtime(&currentTime);

    if (currentDate == NULL)
    {
        printf("Unable to read the current date.\n");
        return;
    }

    today = *currentDate;

    /* Set current date to midnight */

    today.tm_hour = 0;
    today.tm_min = 0;
    today.tm_sec = 0;
    today.tm_isdst = -1;

    todayTime = mktime(&today);

    if (todayTime == (time_t)-1)
    {
        printf("Unable to process the current date.\n");
        return;
    }

    printf("\nID\tName\t\tExpiry Date\tStatus\n");
    printf("--------------------------------------------------\n");

    for (i = 0; i < count; i++)
    {
        time_t expiryTime;

        /* Skip products without an expiry date */

        if (strcmp(products[i].expiryDate, "N/A") == 0)
            continue;

        /* Validate and convert expiry date */

        if (!convertDateToTime(products[i].expiryDate, &expiryTime))
        {
            printf("%d\t%s\t%s\tInvalid Date\n",
                   products[i].id,
                   products[i].name,
                   products[i].expiryDate);

            continue;
        }

        /* Calculate the difference in days */

        seconds = difftime(expiryTime, todayTime);

        if (seconds >= 0)
            daysLeft = (int)((seconds + 43200.0) / 86400.0);
        else
            daysLeft = (int)((seconds - 43200.0) / 86400.0);

        /* Check expired and upcoming expiry dates */

        if (daysLeft < 0)
        {
            printf("%d\t%-15s\t%s\tEXPIRED\n",
                   products[i].id,
                   products[i].name,
                   products[i].expiryDate);

            found++;
        }
        else if (daysLeft <= EXPIRY_ALERT_DAYS)
        {
            printf("%d\t%-15s\t%s\tExpiring Soon (%d days)\n",
                   products[i].id,
                   products[i].name,
                   products[i].expiryDate,
                   daysLeft);

            found++;
        }
    }

    if (found == 0)
    {
        printf("No products require expiry alerts.\n");
    }

    printf("\nTotal products requiring expiry alerts: %d\n", found);
}
