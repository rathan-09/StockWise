#include <stdio.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
#endif

// ================= CONFIGURATION CONSTANTS =================

// Maximum number of products supported in inventory and data file name
#define MAX_PRODUCTS 100
#define NAME_LENGTH 50
#define CATEGORY_LENGTH 30
#define DATE_LENGTH 15
#define EXPIRY_ALERT_DAYS 7
#define DATA_FILE "products.dat"

// ================= ANSI COLOR & STYLE MACROS =================

// Terminal escape codes for colored and styled console output
#define RESET   "\x1b[0m"
#define BOLD    "\x1b[1m"
#define DIM     "\x1b[2m"
#define RED     "\x1b[31m"
#define GREEN   "\x1b[32m"
#define YELLOW  "\x1b[33m"
#define BLUE    "\x1b[34m"
#define CYAN    "\x1b[36m"

// Reusable divider lines for menus and tables
#define MENU_LINE   CYAN "+--------------------------------------------------+" RESET "\n"
#define TABLE_LINE  DIM  "+-----+------------------+----------------+--------+-----------+--------+------------+" RESET "\n"
#define STOCK_LINE  DIM  "+-----+------------------+----------+----------+" RESET "\n"
#define EXP_LINE    DIM  "+-----+------------------+------------+------------------------+" RESET "\n"

// ================= DATA MODEL =================

// Represents a single inventory item stored in memory and saved to disk
typedef struct {
    int id;
    char name[NAME_LENGTH];
    char category[CATEGORY_LENGTH];
    int quantity;
    float price;
    int minimumStock;
    char expiryDate[DATE_LENGTH];
} Product;

// ================= SHARED HELPERS =================

// Enables ANSI color escape sequences in Windows Console terminals
void enableAnsiColors() {
#ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD dwMode = 0;
        if (GetConsoleMode(hOut, &dwMode)) {
            SetConsoleMode(hOut, dwMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
        }
    }
#endif
}

// Consumes remaining characters on the current input line up to newline
void clearLine() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

// Prompts until a non-empty string is entered and trims trailing newline
void getText(const char msg[], char text[], int size) {
    while (1) {
        printf("%s", msg);
        if (fgets(text, size, stdin) == NULL) {
            text[0] = '\0';
            continue;
        }

        int len = (int)strlen(text);
        if (len > 0 && text[len - 1] == '\n') {
            text[len - 1] = '\0';
        } else if (len == size - 1) {
            clearLine();
        }

        if (strlen(text) > 0) {
            break;
        }
        printf(RED "  [!] Input cannot be empty.\n" RESET);
    }
}

// Prompts until an integer >= min is entered
int getNumber(const char msg[], int min) {
    int num;
    while (1) {
        printf("%s", msg);
        if (scanf("%d", &num) == 1 && num >= min) {
            clearLine();
            return num;
        }
        clearLine();
        printf(RED "  [!] Invalid number (must be >= %d).\n" RESET, min);
    }
}

// Prompts until a strictly positive price (> 0) is entered
float getPrice() {
    float price;
    while (1) {
        printf("  Enter price: ");
        if (scanf("%f", &price) == 1 && price > 0) {
            clearLine();
            return price;
        }
        clearLine();
        printf(RED "  [!] Price must be greater than 0.\n" RESET);
    }
}

// Searches the product array by ID and returns its index, or -1 if not found
int findProduct(const Product list[], int count, int id) {
    for (int i = 0; i < count; i++) {
        if (list[i].id == id) {
            return i;
        }
    }
    return -1;
}

// Validates a YYYY-MM-DD date string (including leap years) and optionally converts to time_t
int parseDate(const char date[], time_t *out) {
    int y, m, d;
    int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    char c1, c2;

    if (strlen(date) != 10 || sscanf(date, "%d%c%d%c%d", &y, &c1, &m, &c2, &d) != 5) {
        return 0;
    }
    if (c1 != '-' || c2 != '-' || y < 1900 || m < 1 || m > 12) {
        return 0;
    }

    days[1] = (y % 400 == 0 || (y % 4 == 0 && y % 100 != 0)) ? 29 : 28;
    if (d < 1 || d > days[m - 1]) {
        return 0;
    }

    if (out != NULL) {
        struct tm t = {0};
        t.tm_year = y - 1900;
        t.tm_mon = m - 1;
        t.tm_mday = d;
        t.tm_isdst = -1;
        *out = mktime(&t);
        if (*out == (time_t)-1) {
            return 0;
        }
    }
    return 1;
}

// Prompts until a valid YYYY-MM-DD expiry date or "N/A" is entered
void getDate(char date[]) {
    while (1) {
        getText("  Enter expiry (YYYY-MM-DD or N/A): ", date, DATE_LENGTH);
        if (strcmp(date, "N/A") == 0 || parseDate(date, NULL)) {
            return;
        }
        printf(RED "  [!] Invalid date. Use YYYY-MM-DD or N/A.\n" RESET);
    }
}

// ================= MEMBER 2: PRODUCT MODULE =================

// Adds a new product with an auto-incremented ID to the inventory list
void addProduct(Product list[], int *count) {
    if (*count >= MAX_PRODUCTS) {
        printf(RED "\n  [!] Inventory is full (%d max).\n" RESET, MAX_PRODUCTS);
        return;
    }

    int maxId = 0;
    for (int i = 0; i < *count; i++) {
        if (list[i].id > maxId) {
            maxId = list[i].id;
        }
    }

    int pos = *count;
    list[pos].id = maxId + 1;

    printf(CYAN BOLD "\n--- Add New Product ---\n" RESET);
    getText("  Enter product name: ", list[pos].name, NAME_LENGTH);
    getText("  Enter category: ", list[pos].category, CATEGORY_LENGTH);
    list[pos].quantity = getNumber("  Enter quantity: ", 0);
    list[pos].price = getPrice();
    list[pos].minimumStock = getNumber("  Enter minimum stock: ", 0);
    getDate(list[pos].expiryDate);

    (*count)++;
    printf(GREEN "\n  [OK] Product added! Assigned ID: %d\n" RESET, list[pos].id);
}

// Prints all products in a formatted, bordered table
void displayProducts(const Product list[], int count) {
    if (count == 0) {
        printf(YELLOW "\n  No products found in inventory.\n" RESET);
        return;
    }

    printf(CYAN BOLD "\n  PRODUCT INVENTORY (%d items)\n" RESET, count);
    printf("  " TABLE_LINE);
    printf("  | " BOLD "%-3s" RESET " | " BOLD "%-16s" RESET " | " BOLD "%-14s" RESET " | "
           BOLD "%-6s" RESET " | " BOLD "%-9s" RESET " | " BOLD "%-6s" RESET " | " BOLD "%-10s" RESET " |\n",
           "ID", "Name", "Category", "Qty", "Price", "MinStk", "Expiry");
    printf("  " TABLE_LINE);

    for (int i = 0; i < count; i++) {
        printf("  | %-3d | %-16.16s | %-14.14s | %-6d | %-9.2f | %-6d | %-10.10s |\n",
               list[i].id, list[i].name, list[i].category,
               list[i].quantity, list[i].price, list[i].minimumStock, list[i].expiryDate);
    }
    printf("  " TABLE_LINE);
}

// Finds a product by ID and displays its full details
void searchProduct(const Product list[], int count) {
    if (count == 0) {
        printf(YELLOW "\n  No products found in inventory.\n" RESET);
        return;
    }

    printf(CYAN BOLD "\n--- Search Product ---\n" RESET);
    int idx = findProduct(list, count, getNumber("  Enter Product ID: ", 1));
    if (idx == -1) {
        printf(RED "  [!] Product not found.\n" RESET);
        return;
    }

    printf(GREEN "\n  Product Found:\n" RESET);
    printf("  ID: %d | Name: %s | Category: %s\n",
           list[idx].id, list[idx].name, list[idx].category);
    printf("  Qty: %d | Price: %.2f | Min Stock: %d | Expiry: %s\n",
           list[idx].quantity, list[idx].price, list[idx].minimumStock, list[idx].expiryDate);
}

// Updates a selected field (name, category, price, min stock, or expiry) of a product
void updateProduct(Product list[], int count) {
    if (count == 0) {
        printf(YELLOW "\n  No products found in inventory.\n" RESET);
        return;
    }

    printf(CYAN BOLD "\n--- Update Product ---\n" RESET);
    int idx = findProduct(list, count, getNumber("  Enter Product ID to update: ", 1));
    if (idx == -1) {
        printf(RED "  [!] Product not found.\n" RESET);
        return;
    }

    printf("  Updating: " BOLD "%s" RESET " (ID %d)\n", list[idx].name, list[idx].id);
    int ch = getNumber("  1.Name  2.Category  3.Price  4.MinStock  5.Expiry  0.Cancel: ", 0);

    if (ch == 1) {
        getText("  New name: ", list[idx].name, NAME_LENGTH);
    } else if (ch == 2) {
        getText("  New category: ", list[idx].category, CATEGORY_LENGTH);
    } else if (ch == 3) {
        list[idx].price = getPrice();
    } else if (ch == 4) {
        list[idx].minimumStock = getNumber("  New min stock: ", 0);
    } else if (ch == 5) {
        getDate(list[idx].expiryDate);
    } else if (ch == 0) {
        printf(YELLOW "  Update cancelled.\n" RESET);
        return;
    } else {
        printf(RED "  [!] Invalid update option.\n" RESET);
        return;
    }

    printf(GREEN "  [OK] Product updated successfully!\n" RESET);
}

// ================= MEMBER 3: STOCK MODULE =================

// Increases the quantity of an existing product
void restockProduct(Product list[], int count) {
    if (count == 0) {
        printf(YELLOW "\n  No products available.\n" RESET);
        return;
    }

    printf(CYAN BOLD "\n--- Restock Product ---\n" RESET);
    int idx = findProduct(list, count, getNumber("  Enter Product ID: ", 1));
    if (idx == -1) {
        printf(RED "  [!] Product not found!\n" RESET);
        return;
    }

    int qty = getNumber("  Enter quantity to add: ", 1);
    list[idx].quantity += qty;
    printf(GREEN "  [OK] Restocked %s! Updated Stock: %d\n" RESET,
           list[idx].name, list[idx].quantity);
}

// Decreases product quantity on sale and warns if low-stock threshold is reached
void sellProduct(Product list[], int count) {
    if (count == 0) {
        printf(YELLOW "\n  No products available.\n" RESET);
        return;
    }

    printf(CYAN BOLD "\n--- Sell Product ---\n" RESET);
    int idx = findProduct(list, count, getNumber("  Enter Product ID: ", 1));
    if (idx == -1) {
        printf(RED "  [!] Product not found!\n" RESET);
        return;
    }

    int qty = getNumber("  Enter quantity to sell: ", 1);
    if (qty > list[idx].quantity) {
        printf(RED "  [!] Insufficient stock! Available: %d\n" RESET, list[idx].quantity);
        return;
    }

    list[idx].quantity -= qty;
    printf(GREEN "  [OK] Sale successful! Product: %s | Remaining Stock: %d\n" RESET,
           list[idx].name, list[idx].quantity);

    if (list[idx].quantity <= list[idx].minimumStock) {
        printf(YELLOW "  [ALERT] Low stock reached for %s (Qty: %d, Min: %d)!\n" RESET,
               list[idx].name, list[idx].quantity, list[idx].minimumStock);
    }
}

// ================= MEMBER 4: REPORTS MODULE =================

// Lists all products whose quantity is at or below their minimum stock level
void displayLowStockReport(const Product list[], int count) {
    int found = 0;

    printf(CYAN BOLD "\n  LOW STOCK REPORT\n" RESET);
    for (int i = 0; i < count; i++) {
        if (list[i].quantity <= list[i].minimumStock) {
            if (found == 0) {
                printf("  " STOCK_LINE);
                printf("  | " BOLD "%-3s" RESET " | " BOLD "%-16s" RESET " | "
                       BOLD "%-8s" RESET " | " BOLD "%-8s" RESET " |\n",
                       "ID", "Name", "Qty", "MinStock");
                printf("  " STOCK_LINE);
            }
            printf("  | %-3d | %-16.16s | " YELLOW "%-8d" RESET " | %-8d |\n",
                   list[i].id, list[i].name, list[i].quantity, list[i].minimumStock);
            found++;
        }
    }

    if (found == 0) {
        printf(GREEN "  All products have sufficient stock.\n" RESET);
    } else {
        printf("  " STOCK_LINE);
    }
    printf("  Total low-stock products: %d\n", found);
}

// Lists all products that are expired or expiring within EXPIRY_ALERT_DAYS
void displayExpiryReport(const Product list[], int count) {
    int found = 0;
    time_t now = time(NULL), expTime;
    struct tm today = *localtime(&now);
    today.tm_hour = today.tm_min = today.tm_sec = 0;
    today.tm_isdst = -1;
    time_t todayTime = mktime(&today);

    printf(CYAN BOLD "\n  EXPIRY REPORT (Next %d Days)\n" RESET, EXPIRY_ALERT_DAYS);
    for (int i = 0; i < count; i++) {
        if (strcmp(list[i].expiryDate, "N/A") == 0) {
            continue;
        }
        if (!parseDate(list[i].expiryDate, &expTime)) {
            continue;
        }

        int daysLeft = (int)(difftime(expTime, todayTime) / 86400.0);
        if (daysLeft <= EXPIRY_ALERT_DAYS) {
            if (found == 0) {
                printf("  " EXP_LINE);
                printf("  | " BOLD "%-3s" RESET " | " BOLD "%-16s" RESET " | "
                       BOLD "%-10s" RESET " | " BOLD "%-22s" RESET " |\n",
                       "ID", "Name", "Expiry", "Status");
                printf("  " EXP_LINE);
            }

            if (daysLeft < 0) {
                printf("  | %-3d | %-16.16s | %-10.10s | " RED "%-22s" RESET " |\n",
                       list[i].id, list[i].name, list[i].expiryDate, "EXPIRED");
            } else {
                char status[24];
                snprintf(status, sizeof(status), "Expiring Soon (%d d)", daysLeft);
                printf("  | %-3d | %-16.16s | %-10.10s | " YELLOW "%-22s" RESET " |\n",
                       list[i].id, list[i].name, list[i].expiryDate, status);
            }
            found++;
        }
    }

    if (found == 0) {
        printf(GREEN "  No products require expiry alerts.\n" RESET);
    } else {
        printf("  " EXP_LINE);
    }
    printf("  Total expiry alerts: %d\n", found);
}

// ================= FILE PERSISTENCE =================

// Writes the current product count and product array to the binary data file
void saveProducts(const Product list[], int count) {
    FILE *fp = fopen(DATA_FILE, "wb");
    if (fp == NULL) {
        printf(RED "  [!] Error saving products to %s.\n" RESET, DATA_FILE);
        return;
    }

    if (fwrite(&count, sizeof(int), 1, fp) != 1 ||
        (count > 0 && fwrite(list, sizeof(Product), count, fp) != (size_t)count)) {
        printf(RED "  [!] Error writing product data to %s.\n" RESET, DATA_FILE);
    }
    fclose(fp);
}

// Loads previously saved products from the binary data file on startup
void loadProducts(Product list[], int *count) {
    FILE *fp = fopen(DATA_FILE, "rb");
    if (fp == NULL) {
        *count = 0;
        return;
    }

    if (fread(count, sizeof(int), 1, fp) != 1 || *count < 0 || *count > MAX_PRODUCTS) {
        *count = 0;
        fclose(fp);
        return;
    }

    if (*count > 0) {
        size_t readCount = fread(list, sizeof(Product), *count, fp);
        *count = (int)readCount;
    }
    fclose(fp);
}

// ================= MEMBER 1: MAIN MENU =================

// Prints the main navigation menu using defined styling macros
void printMenu(int count) {
    printf("\n");
    printf("  " MENU_LINE);
    printf("  " CYAN "|" RESET BOLD "         STOCKWISE INVENTORY SYSTEM (%3d  )       " RESET CYAN "|" RESET "\n", count);
    printf("  " MENU_LINE);
    printf("  " CYAN "|" RESET "  1. Add Product           6. Sell Product        " CYAN "|" RESET "\n");
    printf("  " CYAN "|" RESET "  2. Display Products      7. Low Stock Report    " CYAN "|" RESET "\n");
    printf("  " CYAN "|" RESET "  3. Search Product        8. Expiry Report       " CYAN "|" RESET "\n");
    printf("  " CYAN "|" RESET "  4. Update Product        0. Exit                " CYAN "|" RESET "\n");
    printf("  " CYAN "|" RESET "  5. Restock Product                              " CYAN "|" RESET "\n");
    printf("  " MENU_LINE);
}

// Entry point: loads saved inventory, handles user menu loop, and saves on exit
int main() {
    Product products[MAX_PRODUCTS];
    int count = 0;
    int choice;

    enableAnsiColors();
    loadProducts(products, &count);

    while (1) {
        printMenu(count);
        choice = getNumber("\n  Enter choice: ", 0);

        if (choice == 1) {
            addProduct(products, &count);
            saveProducts(products, count);
        } else if (choice == 2) {
            displayProducts(products, count);
        } else if (choice == 3) {
            searchProduct(products, count);
        } else if (choice == 4) {
            updateProduct(products, count);
            saveProducts(products, count);
        } else if (choice == 5) {
            restockProduct(products, count);
            saveProducts(products, count);
        } else if (choice == 6) {
            sellProduct(products, count);
            saveProducts(products, count);
        } else if (choice == 7) {
            displayLowStockReport(products, count);
        } else if (choice == 8) {
            displayExpiryReport(products, count);
        } else if (choice == 0) {
            saveProducts(products, count);
            printf("\n  " MENU_LINE);
            printf("  " CYAN "|" RESET GREEN BOLD "           THANK U FOR USING STOCKWISE!           " RESET CYAN "|" RESET "\n");
            printf("  " MENU_LINE "\n");
            break;
        } else {
            printf(RED "  [!] Invalid choice. Please enter a number from 0 to 8.\n" RESET);
        }
    }

    return 0;
}
