
#include <stdio.h>
#include "stockwise.h"

/* Clear extra characters from keyboard input */
void clearInputBuffer(void)
{
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF)
    {
        /* Discard extra characters */
    }
}

/* Save inventory and display the result */
void saveInventory(const Product products[], int count)
{
    if (saveProducts(products, count))
    {
        printf("\nInventory saved successfully!\n");
    }
    else
    {
        printf("\nError: Could not save inventory!\n");
    }
}

int main(void)
{
    Product products[MAX_PRODUCTS];
    int count;
    int choice;

    /* Load previously saved products */
    count = loadProducts(products, MAX_PRODUCTS);

    printf("====================================\n");
    printf("       WELCOME TO STOCKWISE\n");
    printf("   Inventory Management System\n");
    printf("====================================\n");

    printf("\n%d product(s) loaded successfully.\n", count);

    while (1)
    {
        printf("\n========== MAIN MENU ==========\n");
        printf("1. Add Product\n");
        printf("2. Display Products\n");
        printf("3. Search Product\n");
        printf("4. Update Product\n");
        printf("5. Restock Product\n");
        printf("6. Sell Product\n");
        printf("7. Low Stock Report\n");
        printf("8. Expiry Report\n");
        printf("9. Save Inventory\n");
        printf("0. Save and Exit\n");
        printf("===============================\n");

        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("\nInvalid input! Please enter a number.\n");
            clearInputBuffer();
            continue;
        }

        clearInputBuffer();

        switch (choice)
        {
            case 1:
                addProduct(products, &count);
                saveInventory(products, count);
                break;

            case 2:
                displayProducts(products, count);
                break;

            case 3:
                searchProduct(products, count);
                break;

            case 4:
                updateProduct(products, count);
                saveInventory(products, count);
                break;

            case 5:
                restockProduct(products, count);
                saveInventory(products, count);
                break;

            case 6:
                sellProduct(products, count);
                saveInventory(products, count);
                break;

            case 7:
                displayLowStockReport(products, count);
                break;

            case 8:
                displayExpiryReport(products, count);
                break;

            case 9:
                saveInventory(products, count);
                break;

            case 0:
                saveInventory(products, count);

                printf("\nThank you for using StockWise!\n");
                printf("Exiting application...\n");

                return 0;

            default:
                printf("\nInvalid choice! Please select 0-9.\n");
        }
    }

    return 0;
}
