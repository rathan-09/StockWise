
#include <stdio.h>
#include "stockwise.h"

/* Load products from product.txt */
int loadProducts(Product products[], int maxProducts)
{
    FILE *file;
    char line[256];
    int count = 0;

    file = fopen("product.txt", "r");

    if (file == NULL)
    {
        return 0;
    }

    while (count < maxProducts && fgets(line, sizeof(line), file) != NULL)
    {
        int itemsRead;

        itemsRead = sscanf(line,
                           "%d|%49[^|]|%29[^|]|%d|%f|%d|%10[^\n]",
                           &products[count].id,
                           products[count].name,
                           products[count].category,
                           &products[count].quantity,
                           &products[count].price,
                           &products[count].minimumStock,
                           products[count].expiryDate);

        if (itemsRead == 7)
        {
            count++;
        }
    }

    fclose(file);

    return count;
}

/* Save products into product.txt */
int saveProducts(const Product products[], int count)
{
    FILE *file;
    int i;

    file = fopen("product.txt", "w");

    if (file == NULL)
    {
        return 0;
    }

    for (i = 0; i < count; i++)
    {
        if (fprintf(file, "%d|%s|%s|%d|%.2f|%d|%s\n",
                    products[i].id,
                    products[i].name,
                    products[i].category,
                    products[i].quantity,
                    products[i].price,
                    products[i].minimumStock,
                    products[i].expiryDate) < 0)
        {
            fclose(file);
            return 0;
        }
    }

    if (fclose(file) != 0)
    {
        return 0;
    }

    return 1;
}
