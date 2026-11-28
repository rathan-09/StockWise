
#ifndef STOCKWISE_H
#define STOCKWISE_H

/* Project constants */
#define MAX_PRODUCTS 100
#define NAME_LENGTH 50
#define CATEGORY_LENGTH 30
#define DATE_LENGTH 11
#define EXPIRY_ALERT_DAYS 30

/* Shared Product Structure */
typedef struct
{
    int id;
    char name[NAME_LENGTH];
    char category[CATEGORY_LENGTH];
    int quantity;
    float price;
    int minimumStock;
    char expiryDate[DATE_LENGTH];

} Product;

/* Product Management - Member 2 */
void addProduct(Product products[], int *count);
void displayProducts(const Product products[], int count);
void searchProduct(const Product products[], int count);
void updateProduct(Product products[], int count);

/* Stock Management - Member 3 */
void restockProduct(Product products[], int count);
void sellProduct(Product products[], int count);

/* Reports Management - Member 4 */
void displayLowStockReport(const Product products[], int count);
void displayExpiryReport(const Product products[], int count);

/* Storage Management - Member 1 */
int loadProducts(Product products[], int maxProducts);
int saveProducts(const Product products[], int count);

#endif
