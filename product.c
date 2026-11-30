
/*
    STOCKWISE - Product Management Module
    Member 2

    File: product.c

    Functions:
    1. addProduct()
    2. displayProducts()
    3. searchProduct()
    4. updateProduct()
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <float.h>
#include <errno.h>

#include "stockwise.h"


// =====================================================
// SECTION 1: INPUT HELPER FUNCTIONS
// =====================================================

// Reads a complete line, including spaces.
static int readLine(const char *message, char text[], int size)
{
    printf("%s", message);

    if (fgets(text, size, stdin) == NULL)
        return 0;

    // Remove the newline character.
    if (strchr(text, '\n') != NULL)
    {
        text[strcspn(text, "\n")] = '\0';
    }
    else if (!feof(stdin))
    {
        // Clear extra characters if input is too long.
        int ch;

        while ((ch = getchar()) != '\n' && ch != EOF)
        {
        }

        return -1;
    }

    return 1;
}


// Checks whether a name contains actual characters.
static int hasText(const char text[])
{
    int i = 0;

    while (text[i] != '\0')
    {
        if (text[i] != ' ' && text[i] != '\t')
            return 1;

        i++;
    }

    return 0;
}


// Reads a name or category.
static int readText(const char *message, char text[], int size)
{
    int result;

    while (1)
    {
        result = readLine(message, text, size);

        if (result == 0)
            return 0;

        if (result == -1)
        {
            printf("Input is too long. Try again.\n");
            continue;
        }

        if (!hasText(text))
        {
            printf("This field cannot be empty.\n");
            continue;
        }

        if (strchr(text, '|') != NULL)
        {
            printf("The | character is not allowed.\n");
            continue;
        }

        return 1;
    }
}


// Reads and validates an integer.
static int readInteger(const char *message, int minimum,
                       int maximum, int *number)
{
    char text[100];
    char *end;
    long value;

    while (1)
    {
        if (!readLine(message, text, sizeof(text)))
            return 0;

        errno = 0;
        value = strtol(text, &end, 10);

        // Ignore spaces after the number.
        while (*end == ' ' || *end == '\t')
            end++;

        if (end == text || *end != '\0' ||
            errno == ERANGE ||
            value < minimum || value > maximum)
        {
            printf("Invalid input. Enter a valid number.\n");
            continue;
        }

        *number = (int)value;
        return 1;
    }
}


// Reads and validates the product price.
static int readPrice(float *price)
{
    char text[100];
    char *end;
    double value;

    while (1)
    {
        if (!readLine("Enter product price: ", text, sizeof(text)))
            return 0;

        errno = 0;
        value = strtod(text, &end);

        while (*end == ' ' || *end == '\t')
            end++;

        if (end == text || *end != '\0' ||
            errno == ERANGE || value <= 0 ||
            value > FLT_MAX || value != value)
        {
            printf("Price must be a valid positive number.\n");
            continue;
        }

        *price = (float)value;
        return 1;
    }
}


// =====================================================
// SECTION 2: EXPIRY DATE VALIDATION
// =====================================================

// Checks whether a date is valid.
static int validDate(const char date[])
{
    int year, month, day;
    int daysInMonth[] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    int i;

    // N/A is also accepted.
    if (strcmp(date, "N/A") == 0)
        return 1;

    // Date must contain exactly 10 characters.
    if (strlen(date) != 10)
        return 0;

    // Check the hyphens.
    if (date[4] != '-' || date[7] != '-')
        return 0;

    // Check that all other characters are digits.
    for (i = 0; i < 10; i++)
    {
        if (i == 4 || i == 7)
            continue;

        if (date[i] < '0' || date[i] > '9')
            return 0;
    }

    // Convert date parts into numbers.
    year = (date[0] - '0') * 1000 +
           (date[1] - '0') * 100 +
           (date[2] - '0') * 10 +
           (date[3] - '0');

    month = (date[5] - '0') * 10 +
            (date[6] - '0');

    day = (date[8] - '0') * 10 +
          (date[9] - '0');

    if (month < 1 || month > 12)
        return 0;

    // Check leap year.
    if (year % 400 == 0 ||
        (year % 4 == 0 && year % 100 != 0))
    {
        daysInMonth[1] = 29;
    }

    if (day < 1 || day > daysInMonth[month - 1])
        return 0;

    return 1;
}


// Reads and validates expiry date.
static int readExpiryDate(char date[])
{
    int result;

    while (1)
    {
        result = readLine(
            "Enter expiry date (YYYY-MM-DD or N/A): ",
            date, DATE_LENGTH
        );

        if (result == 0)
            return 0;

        if (result == -1 || !validDate(date))
        {
            printf("Invalid date. Use YYYY-MM-DD or N/A.\n");
            continue;
        }

        return 1;
    }
}


// =====================================================
// SECTION 3: ADD PRODUCT
// =====================================================

void addProduct(Product products[], int *count)
{
    int i;
    int highestID = 0;
    Product *newProduct;

    if (*count >= MAX_PRODUCTS)
    {
        printf("\nInventory is full. Cannot add more products.\n");
        return;
    }

    // Find the highest existing product ID.
    for (i = 0; i < *count; i++)
    {
        if (products[i].id > highestID)
        {
            highestID = products[i].id;
        }
    }

    if (highestID == INT_MAX)
    {
        printf("Cannot generate another product ID.\n");
        return;
    }

    // Select the next available ID.
    newProduct = &products[*count];
    newProduct->id = highestID + 1;

    printf("\n========== ADD NEW PRODUCT ==========\n");

    if (!readText("Enter product name: ",
                  newProduct->name, NAME_LENGTH))
        return;

    if (!readText("Enter product category: ",
                  newProduct->category, CATEGORY_LENGTH))
        return;

    if (!readInteger("Enter initial quantity: ",
                     0, INT_MAX, &newProduct->quantity))
        return;

    if (!readPrice(&newProduct->price))
        return;

    if (!readInteger("Enter minimum stock level: ",
                     0, INT_MAX, &newProduct->minimumStock))
        return;

    if (!readExpiryDate(newProduct->expiryDate))
        return;

    // Increase the product count after successful entry.
    (*count)++;

    printf("\nProduct added successfully!\n");
    printf("Generated Product ID: %d\n", newProduct->id);
}


// =====================================================
// SECTION 4: DISPLAY ALL PRODUCTS
// =====================================================

void displayProducts(const Product products[], int count)
{
    int i;

    if (count == 0)
    {
        printf("\nNo products available in inventory.\n");
        return;
    }

    printf("\n================ STOCKWISE PRODUCT INVENTORY ================\n");

    printf("%-5s %-18s %-15s %-8s %-10s %-10s %-12s\n",
           "ID", "Name", "Category", "Quantity",
           "Price", "Min.Stock", "Expiry");

    printf("--------------------------------------------------------------------------\n");

    for (i = 0; i < count; i++)
    {
        printf("%-5d %-18s %-15s %-8d %-10.2f %-10d %-12s\n",
               products[i].id,
               products[i].name,
               products[i].category,
               products[i].quantity,
               products[i].price,
               products[i].minimumStock,
               products[i].expiryDate);
    }

    printf("--------------------------------------------------------------------------\n");
    printf("Total Products: %d\n", count);
}


// =====================================================
// SECTION 5: SEARCH PRODUCT
// =====================================================

void searchProduct(const Product products[], int count)
{
    int id;
    int i;
    int found = 0;

    if (count == 0)
    {
        printf("\nInventory is empty.\n");
        return;
    }

    if (!readInteger("\nEnter Product ID to search: ",
                     1, INT_MAX, &id))
        return;

    for (i = 0; i < count; i++)
    {
        if (products[i].id == id)
        {
            printf("\n========== PRODUCT DETAILS ==========\n");

            printf("Product ID       : %d\n", products[i].id);
            printf("Product Name     : %s\n", products[i].name);
            printf("Category         : %s\n", products[i].category);
            printf("Quantity         : %d\n", products[i].quantity);
            printf("Price            : %.2f\n", products[i].price);
            printf("Minimum Stock    : %d\n", products[i].minimumStock);
            printf("Expiry Date      : %s\n", products[i].expiryDate);

            found = 1;
            break;
        }
    }

    if (!found)
    {
        printf("\nProduct with ID %d was not found.\n", id);
    }
}


// =====================================================
// SECTION 6: UPDATE PRODUCT
// =====================================================

void updateProduct(Product products[], int count)
{
    int id;
    int i;
    int choice;
    int found = 0;

    char newName[NAME_LENGTH];
    char newCategory[CATEGORY_LENGTH];
    char newExpiry[DATE_LENGTH];

    if (count == 0)
    {
        printf("\nNo products available to update.\n");
        return;
    }

    if (!readInteger("\nEnter Product ID to update: ",
                     1, INT_MAX, &id))
        return;

    // Search for the product.
    for (i = 0; i < count; i++)
    {
        if (products[i].id == id)
        {
            found = 1;
            break;
        }
    }

    if (!found)
    {
        printf("\nProduct not found.\n");
        return;
    }

    // Display update options.
    while (1)
    {
        printf("\n========== UPDATE PRODUCT ==========\n");

        printf("1. Update Product Name\n");
        printf("2. Update Category\n");
        printf("3. Update Price\n");
        printf("4. Update Minimum Stock\n");
        printf("5. Update Expiry Date\n");
        printf("0. Finish Updating\n");

        if (!readInteger("Enter your choice: ",
                         0, 5, &choice))
            return;

        if (choice == 0)
        {
            printf("\nProduct update completed.\n");
            break;
        }

        switch (choice)
        {
            case 1:

                if (readText("Enter new product name: ",
                             newName, NAME_LENGTH))
                {
                    strcpy(products[i].name, newName);
                    printf("Product name updated.\n");
                }
                break;


            case 2:

                if (readText("Enter new category: ",
                             newCategory, CATEGORY_LENGTH))
                {
                    strcpy(products[i].category, newCategory);
                    printf("Category updated.\n");
                }
                break;


            case 3:

                if (readPrice(&products[i].price))
                    printf("Price updated.\n");

                break;


            case 4:

                if (readInteger("Enter new minimum stock: ",
                                0, INT_MAX,
                                &products[i].minimumStock))
                {
                    printf("Minimum stock updated.\n");
                }

                break;


            case 5:

                if (readExpiryDate(newExpiry))
                {
                    strcpy(products[i].expiryDate, newExpiry);
                    printf("Expiry date updated.\n");
                }

                break;
        }
    }
}
