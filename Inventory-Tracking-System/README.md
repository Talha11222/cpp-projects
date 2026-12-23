# Inventory Tracking & Online Shopping System

A dual-role C++ Object-Oriented Programming (OOP) console application combining **Administrator Inventory Management** and a **Customer Online Shopping System** with file-based persistence.

---

## Project Overview

Implemented in `inventory_tracking.cpp`, this system provides separate **Administrator** and **Customer** portals. Administrators manage the store's product catalog and monitor orders, while customers browse products, manage a shopping cart with tiered discounts, fund a wallet, and place orders.

## Main Features

### Administrator Portal
- **Password Authentication:** Protected login (default password: `admin123`, up to 5 attempts).
- **Inventory Management:** Add products (with duplicate ID prevention, up to `MAX_PRODUCTS = 200`), view all products, update stock quantities, and delete products.
- **Order Monitoring:** View all customer orders recorded in `orders.txt`.
- **Persistent Catalog:** Automatically loads from and saves to `products.txt`.

### Customer Portal
- **Product Browsing:** View all available products with ID, name, price, and current stock.
- **Shopping Cart:** Add products (up to `MAX_CART = 100`) with stock validation, remove items, and view itemized cart totals.
- **Automatic Tiered Discounts:**
  - 10% discount on cart subtotals over \$1,000.
  - 15% discount on cart subtotals over \$2,000.
- **Wallet & Checkout:** Add funds to wallet, generate an invoice, deduct purchased quantities from store inventory, and save orders to `orders.txt`.
- **Order History & Profile:** View personal order history filtered by username and inspect wallet balance.

## Programming Concepts Demonstrated

- **Abstraction:** Abstract base class `User` with pure virtual functions `login()`, `viewProfile()`, and `dashboard()`.
- **Inheritance & Polymorphism:** `Admin` and `Customer` inherit from `User` and override its virtual methods; `showUserDashboard(User*)` demonstrates polymorphic dispatch.
- **Encapsulation:** Private attributes with validation in setters/getters across `Product`, `Cart`, `Order`, `Customer`, and `Admin`.
- **Composition & Aggregation:** `Cart` contains an array of `CartItem` objects (each holding a `Product`); `Customer` contains `Cart`, `Order`, and an `Admin*` pointer.
- **Friend Functions:** `Customer::viewAllProducts()` and `Customer::addProductToCart()` are declared as `friend` functions of `Admin`.
- **File I/O:** Uses `std::ifstream` and `std::ofstream` for `products.txt` and `orders.txt`.

## Technologies Used

- **Language:** C++
- **Standard Libraries:** `<iostream>`, `<fstream>`, `<string>`, `<cstdlib>`

## How to Compile and Run

### Windows (MinGW / g++)
```bash
g++ inventory_tracking.cpp -o inventory_tracking.exe
.\inventory_tracking.exe
```

### Linux / macOS
```bash
g++ inventory_tracking.cpp -o inventory_tracking
./inventory_tracking
```
