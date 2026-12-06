<div align="center">

# 📦 StockWise

### Terminal-Based Inventory Management System — Built Entirely in C

<p>
  <img src="https://img.shields.io/badge/Language-C-00599C?style=for-the-badge&logo=c&logoColor=white" alt="Language: C" />
  <img src="https://img.shields.io/badge/Interface-Terminal-20232A?style=for-the-badge" alt="Terminal interface" />
  <img src="https://img.shields.io/badge/Storage-Local%20Binary%20File-2E8B57?style=for-the-badge" alt="Local binary file storage" />
  <img src="https://img.shields.io/badge/Capacity-100%20Products-6A5ACD?style=for-the-badge" alt="Maximum 100 products" />
</p>

**A simple, practical C project for managing products, stock movement, and inventory alerts.**

[Repository](https://github.com/rathan-09/StockWise) · [Features](#-features) · [Installation](#-installation) · [How-to-use](#-using-stockwise-in-a-store) · [Demo](#-terminal-demo)

</div>

---

## 🧾 About the Project

**StockWise** is a menu-driven, terminal-based inventory management program written in **C**. It is designed for a small shop or store that needs a straightforward way to maintain a product list, record stock coming in and going out, and identify products that need attention.

The program keeps product records in an array while it is running and stores the inventory locally in a binary file named `products.dat`. When StockWise starts, it attempts to load the saved inventory. Changes are saved after product or stock operations and when the user exits.

StockWise is a learning project demonstrating core C programming concepts, including **structures, arrays, functions, loops, conditional statements, input validation, date handling, and file handling**.

> **Project scope:** StockWise is a local command-line inventory tool. It is not a point-of-sale (POS) terminal, an online service, or a multi-user inventory platform.

## ✨ Features

| Feature | What it does |
|---|---|
| ➕ **Add Product** | Adds a product with an automatically assigned ID and validated details. |
| 📋 **Display Products** | Shows the complete inventory in a formatted table. |
| 🔎 **Search Product** | Finds and displays a product using its ID. |
| ✏️ **Update Product** | Updates a product's name, category, price, minimum-stock level, or expiry date. |
| 📥 **Restock Product** | Adds a received quantity to the selected product's current stock. |
| 🛒 **Sell Product** | Reduces stock after a sale and prevents a sale quantity greater than the available stock. |
| ⚠️ **Low Stock Report** | Lists products whose quantity is at or below their minimum-stock level. |
| 📅 **Expiry Report** | Lists expired products and products expiring within the next **7 days**. |
| 💾 **Automatic Local Saving** | Saves product records to `products.dat` and reloads them on the next run. |
| 🎨 **Terminal Styling** | Uses ANSI colours and formatted tables to make the terminal output easier to read. |

## 🧭 Main Menu

The program displays the following menu after loading the saved inventory:

<div align="center">
<table>
  <thead>
    <tr>
      <th align="center" width="80">Choice</th>
      <th align="left" width="340">Operation</th>
      <th align="center" width="80">Choice</th>
      <th align="left" width="340">Operation</th>
    </tr>
  </thead>
  <tbody>
    <tr>
      <td align="center"><code>1</code></td>
      <td>Add Product</td>
      <td align="center"><code>5</code></td>
      <td>Restock Product</td>
    </tr>
    <tr>
      <td align="center"><code>2</code></td>
      <td>Display Products</td>
      <td align="center"><code>6</code></td>
      <td>Sell Product</td>
    </tr>
    <tr>
      <td align="center"><code>3</code></td>
      <td>Search Product</td>
      <td align="center"><code>7</code></td>
      <td>Low Stock Report</td>
    </tr>
    <tr>
      <td align="center"><code>4</code></td>
      <td>Update Product</td>
      <td align="center"><code>8</code></td>
      <td>Expiry Report</td>
    </tr>
    <tr>
      <td align="center"><code>0</code></td>
      <td colspan="3">Save and Exit</td>
    </tr>
  </tbody>
</table>
</div>

The number shown in the menu title represents the current number of products in the inventory.

## 🧱 Product Information

Each product is represented by a C `struct` containing these fields:

| Field | Meaning |
|---|---|
| `id` | Unique numeric ID assigned by StockWise. |
| `name` | Product name. |
| `category` | Product category. |
| `quantity` | Current number of units in stock. |
| `price` | Product price entered by the user. |
| `minimumStock` | Stock threshold used by the low-stock report. |
| `expiryDate` | Expiry date in `YYYY-MM-DD` format, or `N/A`. |

**Current limits and validation rules**

- Maximum inventory capacity: **100 products**.
- Product names and categories cannot be left empty.
- Initial quantity and minimum-stock values must be integers greater than or equal to `0`.
- Price must be greater than `0`.
- Restock and sale quantities must be integers greater than or equal to `1`.
- A sale is rejected when the requested quantity is greater than the available stock.
- Expiry accepts `YYYY-MM-DD` or `N/A`; invalid calendar dates are rejected.
- Product IDs are assigned as one greater than the highest ID currently in the inventory.

## ⚙️ How StockWise Works

```mermaid
flowchart TD
    A([Start]) --> B[Load saved inventory from products.dat]
    B --> C[Display main menu]
    C --> D{User choice}
    D -->|1| E[Add product]
    D -->|2| F[Display inventory]
    D -->|3| G[Search product]
    D -->|4| H[Update product]
    D -->|5| I[Restock product]
    D -->|6| J[Sell product]
    D -->|7| K[Low-stock report]
    D -->|8| L[Expiry report]
    D -->|0| M[Save inventory]
    E --> N[Save updated inventory]
    H --> N
    I --> N
    J --> N
    F --> C
    G --> C
    K --> C
    L --> C
    N --> C
    M --> O([Exit])
```

### Inventory alert rules

- **Low stock:** a product appears when `quantity <= minimumStock`.
- **Expiry:** `N/A` and invalid dates are skipped. A product appears when it is already expired or when it expires within the next **7 days**. Expired products are labelled `EXPIRED`; upcoming dates are labelled `Expiring Soon`.

## 🧪 Algorithm and Terminal-Demo Comparison

The algorithm diagrams describe the intended program logic. The terminal screenshots in the supplied demonstration PDF show the program carrying out the corresponding operations. The comparison below keeps the two types of evidence separate.

| Operation | Algorithm diagram | Terminal demonstration | What the demonstration shows |
|---|---|---|---|
| Main program | [Main program flowchart](docs/algorithms/01-main-program.webp) | [Main menu](docs/screenshots/01-main-menu.png) and [Exit](docs/screenshots/10-exit.png) | The menu displays choices `1`–`8` and `0`; choosing `0` displays the exit message. |
| Add product | [Add product flowchart](docs/algorithms/02-add-product.webp) | [Add product](docs/screenshots/02-add-product.png) | Chilli Powder is entered and receives the next ID, `7`. |
| Display products | [Display products flowchart](docs/algorithms/03-display-products.webp) | [Inventory table](docs/screenshots/03-display-products.png) | The table displays seven products and their IDs, names, categories, quantities, prices, minimum-stock values, and expiry dates. |
| Search product | [Search flowchart](docs/algorithms/04-search-product.webp) | [Search result](docs/screenshots/04-search-product.png) | Searching for ID `4` returns Organic Eggs and its stored details. |
| Update product | [Update flowchart](docs/algorithms/05-update-product.webp) | [Update result](docs/screenshots/05-update-product.png) | The price of Greek Yogurt (ID `2`) is changed to `25.25`. |
| Restock product | [Restock flowchart](docs/algorithms/06-restock-product.webp) | [Restock result](docs/screenshots/06-restock-product.png) | Adding `12` units to Sourdough Bread (ID `3`) changes its stock from `4` to `16`. |
| Sell product | [Sell flowchart](docs/algorithms/07-sell-product.webp) | [Sale result](docs/screenshots/07-sell-product.png) | Selling `2` Steel Bottles (ID `6`) changes the remaining stock from `25` to `23`. |
| Low-stock report | [Low-stock flowchart](docs/algorithms/08-low-stock-report.webp) | [Low-stock report](docs/screenshots/08-low-stock-report.png) | Fresh Milk (`2` units against a minimum of `5`) and Organic Eggs (`0` against `8`) are listed; the total is `2`. |
| Expiry report | [Expiry flowchart](docs/algorithms/09-expiry-report.webp) | [Expiry report](docs/screenshots/09-expiry-report.png) | The report lists one expired product and two products expiring within the alert window; the total is `3`. |
| Save products | [Save-products flowchart](docs/algorithms/10-save-products.webp) | No separate save-operation screen in the supplied capture | The source code writes the product count and product records to `products.dat` after add, update, restock, and sell operations, and on exit. |
| Load products | [Load-products flowchart](docs/algorithms/11-load-products.webp) | No separate restart screen in the supplied capture | The source code attempts to read the saved count and product records from `products.dat` at startup. |

### Notes on the supplied demonstration sequence

- The PDF contains **10 terminal screenshots**: the menu, eight operation screens, and the exit screen.
- The inventory table is captured after the new product is added, but before the later update, restock, and sale examples. Therefore, its values are the earlier state of the demonstration, not the final state after every subsequent action.
- The save/load algorithms are included in the algorithm set and are implemented in the supplied C source. The terminal capture does not separately show closing and restarting the program to demonstrate persistence, so the README does not present that restart as a screenshot-verified test.

## 📸 Terminal Demo

The following images are extracted from the 10-page terminal walkthrough supplied with the project.

<div align="center">
<table>
<tr>
<td width="420" valign="top">

<details>
<summary><strong>01 — Main menu</strong></summary>
<br />
<img src="docs/screenshots/01-main-menu.png" alt="StockWise main menu" />
</details>

<details>
<summary><strong>02 — Add product</strong></summary>
<br />
<img src="docs/screenshots/02-add-product.png" alt="Adding Chilli Powder" />
</details>

<details>
<summary><strong>03 — Display inventory</strong></summary>
<br />
<img src="docs/screenshots/03-display-products.png" alt="Seven-product inventory table" />
</details>

<details>
<summary><strong>04 — Search product</strong></summary>
<br />
<img src="docs/screenshots/04-search-product.png" alt="Search result for Organic Eggs" />
</details>

<details>
<summary><strong>05 — Update product</strong></summary>
<br />
<img src="docs/screenshots/05-update-product.png" alt="Updating Greek Yogurt price" />
</details>

</td>
<td width="420" valign="top">

<details>
<summary><strong>06 — Restock product</strong></summary>
<br />
<img src="docs/screenshots/06-restock-product.png" alt="Restocking Sourdough Bread" />
</details>

<details>
<summary><strong>07 — Sell product</strong></summary>
<br />
<img src="docs/screenshots/07-sell-product.png" alt="Selling Steel Bottles" />
</details>

<details>
<summary><strong>08 — Low-stock report</strong></summary>
<br />
<img src="docs/screenshots/08-low-stock-report.png" alt="Low-stock report" />
</details>

<details>
<summary><strong>09 — Expiry report</strong></summary>
<br />
<img src="docs/screenshots/09-expiry-report.png" alt="Expiry report" />
</details>

<details>
<summary><strong>10 — Exit screen</strong></summary>
<br />
<img src="docs/screenshots/10-exit.png" alt="StockWise exit message" />
</details>

</td>
</tr>
</table>
</div>

## 🗂️ Algorithm Flowcharts

The flowcharts below correspond to the program's main operations and storage routines. Select a diagram to open it.

<div align="center">
<table>
  <thead>
    <tr>
      <th align="left" width="180">Diagram</th>
      <th align="left" width="240">File</th>
      <th align="left" width="180">Diagram</th>
      <th align="left" width="240">File</th>
    </tr>
  </thead>
  <tbody>
    <tr>
      <td>Main program</td>
      <td><a href="docs/algorithms/01-main-program.webp">01 — Main program</a></td>
      <td>Sell product</td>
      <td><a href="docs/algorithms/07-sell-product.webp">07 — Sell product</a></td>
    </tr>
    <tr>
      <td>Add product</td>
      <td><a href="docs/algorithms/02-add-product.webp">02 — Add product</a></td>
      <td>Low-stock report</td>
      <td><a href="docs/algorithms/08-low-stock-report.webp">08 — Low-stock report</a></td>
    </tr>
    <tr>
      <td>Display products</td>
      <td><a href="docs/algorithms/03-display-products.webp">03 — Display products</a></td>
      <td>Expiry report</td>
      <td><a href="docs/algorithms/09-expiry-report.webp">09 — Expiry report</a></td>
    </tr>
    <tr>
      <td>Search product</td>
      <td><a href="docs/algorithms/04-search-product.webp">04 — Search product</a></td>
      <td>Save products</td>
      <td><a href="docs/algorithms/10-save-products.webp">10 — Save products</a></td>
    </tr>
    <tr>
      <td>Update product</td>
      <td><a href="docs/algorithms/05-update-product.webp">05 — Update product</a></td>
      <td>Load products</td>
      <td><a href="docs/algorithms/11-load-products.webp">11 — Load products</a></td>
    </tr>
    <tr>
      <td>Restock product</td>
      <td><a href="docs/algorithms/06-restock-product.webp">06 — Restock product</a></td>
      <td colspan="2"></td>
    </tr>
  </tbody>
</table>
</div>

## 🖥️ Installation

### Requirements

- **Git** (or download the repository as a ZIP file).
- A C compiler that supports **C99 or later**. GCC is used in the commands below.
- On Windows, a GCC toolchain such as **MinGW** or **MinGW-w64**.
- A terminal such as Windows PowerShell, Command Prompt, or a Linux/macOS shell.

No database, SQL server, web server, or third-party C framework is required.

### 1. Clone the repository

Open a terminal and run:

```bash
git clone https://github.com/rathan-09/StockWise.git
cd StockWise
```

Alternatively, download the repository ZIP from GitHub and extract it. Open a terminal in the extracted `StockWise` folder.

### 2. Compile the program

**Windows (MinGW / GCC):**

```bash
gcc -std=c99 -Wall -Wextra stockwise_final.c -o StockWise.exe
```

**Linux or macOS (GCC):**

```bash
gcc -std=c99 -Wall -Wextra stockwise_final.c -o stockwise
```

Run the compile command from the `StockWise` folder containing `stockwise_final.c`.

### 3. Run StockWise

**Windows PowerShell:**

```powershell
.\StockWise.exe
```

**Windows Command Prompt:**

```bat
StockWise.exe
```

**Linux or macOS:**

```bash
./stockwise
```

On the first run, if `products.dat` does not exist, StockWise starts with an empty inventory. The data file is created or updated when the program saves the inventory.

## 🏪 Using StockWise in a Store

A simple day-to-day workflow for a small store could look like this:

1. **Set up the inventory:** choose `1. Add Product` and enter each product's name, category, current quantity, price, minimum-stock level, and expiry date (or `N/A`). Add one record for each product you want to track.
2. **Check the inventory:** choose `2. Display Products` to review the complete list, or `3. Search Product` to look up a particular item by ID.
3. **Correct product details:** choose `4. Update Product` to edit its name, category, price, minimum-stock level, or expiry date. Quantity is changed through restocking or selling, not through the update menu.
4. **Record incoming stock:** after receiving stock, choose `5. Restock Product`, enter the product ID, and enter the quantity received.
5. **Record outgoing stock:** after a sale, choose `6. Sell Product` and enter the product ID and quantity sold. Stock is reduced only when enough units are available.
6. **Review reorder needs:** choose `7. Low Stock Report`. Products at or below their configured minimum-stock level appear in this report.
7. **Check expiry dates:** choose `8. Expiry Report`. Review expired and near-expiry products and take the store's appropriate stock-handling action.
8. **Finish safely:** choose `0. Exit`. StockWise saves the inventory before closing.

**Practical setup tip:** choose a minimum-stock value for each product that reflects how much stock your store wants to keep available. The report uses the value entered for that product; it does not calculate reorder quantities automatically.

## 💾 Data Storage

- Inventory is stored in a local binary file named **`products.dat`** in the program's working directory.
- The save routine opens the file in binary write mode (`wb`), writes the product count, and then writes the product records.
- The load routine opens the file in binary read mode (`rb`), validates the saved count against the configured maximum, and reads the saved records.
- The program saves after add, update, restock, and sell operations, and again when the user exits.
- The data file is created at runtime; it is not a source-code file. Do not manually edit it as if it were a text file.

**Store-data caution:** `products.dat` may contain your store's inventory information. Keep a backup in a safe place and avoid committing real store data to a public repository. The binary file stores C structure records directly, so it is intended for use with a compatible build of this program rather than as a portable data-exchange format.

## 📁 Project Structure

```text
StockWise/
├── stockwise_final.c   # Complete StockWise C source (menu, product, stock, reports, file I/O)
├── products.dat        # Binary inventory data file (created/updated at runtime)
├── .gitignore          # Git ignore rules
├── README.md           # Project documentation
└── docs/
    ├── algorithms/     # 11 algorithm flowcharts (.webp)
    └── screenshots/    # 10 terminal walkthrough screenshots (.png)
```

## 🧠 C Concepts Demonstrated

- **Structures:** the `Product` structure groups the fields belonging to one inventory item.
- **Arrays:** an array of `Product` records stores up to 100 products while the program runs.
- **Functions:** separate functions handle product operations, stock operations, reports, and file persistence.
- **Loops and conditions:** menu navigation, inventory scanning, validation, and alert checks.
- **Input handling:** `scanf()` and `fgets()` are used for numeric and text input, with helper routines to validate entries and clear the input line.
- **File handling:** `fopen()`, `fread()`, `fwrite()`, and `fclose()` support binary saving and loading.
- **Date and time:** `time.h`, date validation, `mktime()`, and `difftime()` support expiry calculations.
- **Preprocessor directives:** macros store configuration values and terminal styles; `_WIN32` guards Windows-specific console support.

## 📌 Current Scope and Limitations

The supplied implementation is intentionally focused on the core inventory workflow. It currently has the following boundaries:

- Supports up to **100 products** in one local inventory.
- Uses a terminal menu; there is no graphical interface or web dashboard.
- Stores data locally in one binary file; cloud sync and multi-device access are not included.
- Does not include user accounts, staff permissions, or simultaneous multi-user editing.
- Does not create invoices, receipts, tax calculations, barcode scans, or a transaction history.
- The sell operation reduces stock quantity; it is not connected to a payment system or a separate sales ledger.
- The reports are limited to low-stock and expiry alerts.

These boundaries describe the supplied C implementation and help set realistic expectations when using it in a real shop.

---

<div align="center">

**StockWise — Keep track of products. Stay aware of stock.**

Made as a C programming project.

</div>
