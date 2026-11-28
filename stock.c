/* =====================================================
   STOCKWISE - STOCK MANAGEMENT MODULE
   File Name: stock.c
   Member 3: Stock Management

   Functions:
   1. restockProduct()
   2. sellProduct()
   ===================================================== */

#include "stockwise.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>


/* SECTION 1: PRIVATE INPUT VALIDATION FUNCTION
   Reads a whole number from the user.
   Rejects invalid characters and out-of-range values.*/

static int readInteger(const char *prompt, int *value)
{
    char input[100];
    char *endPtr;
    long number;
    int ch;

    printf("%s", prompt);

    while (fgets(input, sizeof(input), stdin) != NULL)
    {
        /* Handle input lines that are too long. */
        if (strchr(input, '\n') == NULL && !feof(stdin))
        {
            while ((ch = getchar()) != '\n' && ch != EOF)
            {
                /* Discard remaining characters. */
            }

            return 0;
        }

        errno = 0;

        number = strtol(input, &endPtr, 10);

        /* Check whether the input contains a number. */
        if (endPtr == input)
        {
            char *check = input;

            while (isspace((unsigned char)*check))
            {
                check++;
            }

            /* Skip an empty line, such as a leftover menu newline. */
            if (*check == '\0')
            {
                continue;
            }

            return 0;
        }

        /* Allow spaces after the number, but nothing else. */
        while (isspace((unsigned char)*endPtr))
        {
            endPtr++;
        }

        if (*endPtr != '\0' ||
            errno == ERANGE ||
            number < INT_MIN ||
            number > INT_MAX)
        {
            return 0;
        }

        *value = (int)number;

        return 1;
    }

    return 0;
}

/*   SECTION 2: PRIVATE PRODUCT SEARCH FUNCTION

   Searches for a product using its unique ID.
   Returns its array position if found.
   Returns -1 if the product does not exist.*/

static int findProductIndex(const Product products[], int count, int productID)
{
    int i;

    for (i = 0; i < count; i++)
    {
        if (products[i].id == productID)
        {
            return i;
        }
    }

    return -1;
}


/* SECTION 3: RESTOCK PRODUCT

   Increases the quantity of an existing product.*/

void restockProduct(Product products[], int count)
{
    int productID;
    int quantity;
    int index;

    /* Check whether the product list is valid. */
    if (products == NULL || count <= 0 || count > MAX_PRODUCTS)
    {
        printf("\nNo valid products are available.\n");
        return;
    }

    /* Ask for the product ID. */
    if (!readInteger("\nEnter Product ID: ", &productID))
    {
        printf("Invalid Product ID input.\n");
        return;
    }

    /* Search for the product. */
    index = findProductIndex(products, count, productID);

    if (index == -1)
    {
        printf("Product not found!\n");
        return;
    }

    /* Check the existing stock value. */
    if (products[index].quantity < 0)
    {
        printf("Error: Existing stock quantity is invalid.\n");
        return;
    }

    /* Ask for the quantity to add. */
    if (!readInteger("Enter quantity to add: ", &quantity))
    {
        printf("Invalid quantity input.\n");
        return;
    }

    /* Quantity must be positive. */
    if (quantity <= 0)
    {
        printf("Quantity must be greater than zero.\n");
        return;
    }

    /* Prevent integer overflow during addition. */
    if (quantity > INT_MAX - products[index].quantity)
    {
        printf("Error: Stock quantity limit exceeded.\n");
        return;
    }

    /* Increase the existing stock. */
    products[index].quantity += quantity;

    /* Display the updated stock. */
    printf("\nRestocking successful!\n");

    printf("Product: %s\n", products[index].name);
    printf("Updated Stock: %d\n", products[index].quantity);
}


/* SECTION 4: SELL PRODUCT

   Decreases the quantity of an existing product.
   Prevents selling more than available stock. */

void sellProduct(Product products[], int count)
{
    int productID;
    int quantity;
    int index;

    /* Check whether the product list is valid. */
    if (products == NULL || count <= 0 || count > MAX_PRODUCTS)
    {
        printf("\nNo valid products are available.\n");
        return;
    }

    /* Ask for the product ID. */
    if (!readInteger("\nEnter Product ID: ", &productID))
    {
        printf("Invalid Product ID input.\n");
        return;
    }

    /* Search for the product. */
    index = findProductIndex(products, count, productID);

    if (index == -1)
    {
        printf("Product not found!\n");
        return;
    }

    /* Check the existing stock value. */
    if (products[index].quantity < 0)
    {
        printf("Error: Existing stock quantity is invalid.\n");
        return;
    }

    /* Ask how many units are being sold. */
    if (!readInteger("Enter quantity to sell: ", &quantity))
    {
        printf("Invalid quantity input.\n");
        return;
    }

    /* Quantity must be positive. */
    if (quantity <= 0)
    {
        printf("Quantity must be greater than zero.\n");
        return;
    }

    /* Prevent selling more than available stock. */
    if (quantity > products[index].quantity)
    {
        printf("Insufficient stock!\n");
        printf("Available Stock: %d\n", products[index].quantity);
        return;
    }

    /* Decrease the existing stock. */
    products[index].quantity -= quantity;

    /* Display the updated stock. */
    printf("\nSale successful!\n");

    printf("Product: %s\n", products[index].name);
    printf("Updated Stock: %d\n", products[index].quantity);
}
