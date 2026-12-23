// ===============================================
// ONLINE SHOPPING SYSTEM
// ALL 4 OOP PILLARS: ENCAPSULATION, INHERITANCE, 
// POLYMORPHISM, ABSTRACTION
// ===============================================

#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>  // For system("cls") or system("clear")
using namespace std;

// ===============================================
// CONSTANTS
// ===============================================
const int MAX_PRODUCTS = 200;
const int MAX_CART = 100;

// ===============================================
// FUNCTION TO CLEAR SCREEN
// ===============================================
void clearScreen()
{
    #ifdef _WIN32
        system("cls");  // For Windows
    #else
        system("clear"); // For Linux/Mac
    #endif
}

// ===============================================
// FUNCTION TO PAUSE AND WAIT FOR ENTER KEY
void waitForEnter()
{
    cout << "\nPress Enter to continue...";
    cin.ignore(1000,'\n');
    cin.get();
}
void showLogo()
{
    cout << "\n========================================\n";
    cout << "        ONLINE SHOPPING CENTER\n";
    cout << "========================================\n";
    cout << "        Welcome to Our System\n";
    cout << "========================================\n\n";
}

// ===============================================
// 1. ABSTRACTION (Using Abstract Class)
// ===============================================
class User
{
protected:
    string username;

public:
    virtual void login() = 0;
    virtual void viewProfile() = 0;
    virtual void dashboard() = 0;
    
    void setUser(string u)
    {
        username = u;
    }
    
    string getUser()
    {
        return username;
    }
    
    void showWelcome()
    {
        cout << "Welcome " << username << "!\n";
    }
};

// ===============================================
// 2. ENCAPSULATION (Data Hiding)
// ===============================================
class Product
{
private:
    int id;
    string name;
    float price;
    int stock;

public:
    Product()
    {
        id = 0;
        name = "";
        price = 0;
        stock = 0;
    }

    void setId(int i)
    {
        if(i > 0)
            id = i;
        else
            cout << "Invalid ID!\n";
    }
    
    void setName(string n)
    {
        if(n != "")
            name = n;
    }
    
    void setPrice(float p)
    {
        if(p > 0)
            price = p;
        else
            cout << "Price must be positive!\n";
    }
    
    void setStock(int s)
    {
        if(s >= 0)
            stock = s;
        else
            cout << "Stock cannot be negative!\n";
    }
    
    void setProduct(int i, string n, float p, int s)
    {
        setId(i);
        setName(n);
        setPrice(p);
        setStock(s);
    }

    int getId() { return id; }
    string getName() { return name; }
    float getPrice() { return price; }
    int getStock() { return stock; }
    
    void reduceStock(int qty=1)
{
    if(stock>=qty)
        stock-=qty;
}
    
    bool isAvailable()
    {
        return stock > 0;
    }
    
    void display()
    {
        cout << "ID: " << id 
             << " | " << name 
             << " | $" << price 
             << " | Stock: " << stock << endl;
    }
};

// ===============================================
// CART ITEM CLASS
// ===============================================
class CartItem
{
public:
    Product product;
    int quantity;
    
    CartItem() : quantity(0) {}
    
    float getTotal()
    {
        return product.getPrice() * quantity;
    }
};

// ===============================================
// CART CLASS
// ===============================================
class Cart
{
private:
    CartItem items[MAX_CART];
    int itemCount;

public:
    Cart()
    {
        itemCount = 0;
    }

    void addProduct(Product p)
    {
        if (itemCount >= MAX_CART)
        {
            cout << "Cart is full!\n";
            return;
        }

        if (!p.isAvailable())
        {
            cout << "Product out of stock!\n";
            return;
        }
        
        for(int i = 0; i < itemCount; i++)
        {
            if(items[i].product.getId() == p.getId())
            {
                items[i].quantity++;
                cout << "Quantity increased to " << items[i].quantity << endl;
                return;
            }
        }

        items[itemCount].product = p;
        items[itemCount].quantity = 1;
        itemCount++;
        cout << "Product added to cart!\n";
    }
    
    void removeProduct(int productId)
    {
        for(int i = 0; i < itemCount; i++)
        {
            if(items[i].product.getId() == productId)
            {
                if(items[i].quantity > 1)
                {
                    items[i].quantity--;
                    cout << "Removed one unit. Remaining: " << items[i].quantity << endl;
                }
                else
                {
                    for(int j = i; j < itemCount - 1; j++)
                    {
                        items[j] = items[j+1];
                    }
                    itemCount--;
                    cout << "Product removed from cart!\n";
                }
                return;
            }
        }
        cout << "Product not in cart!\n";
    }

    void viewCart()
    {
        if (itemCount == 0)
        {
            cout << "Cart is empty!\n";
            return;
        }

        cout << "\n========== YOUR CART ==========\n";
        float total = 0;
        
        for (int i = 0; i < itemCount; i++)
        {
            cout << items[i].quantity << "x " << items[i].product.getName() 
                 << " = $" << items[i].getTotal() << endl;
            total += items[i].getTotal();
        }
        
        cout << "-----------------------------\n";
        cout << "Subtotal: $" << total << endl;
        
        float discount = 0;
        if (total > 2000)
            discount = total * 0.15;
        else if (total > 1000)
            discount = total * 0.10;
            
        if(discount > 0)
        {
            cout << "Discount: -$" << discount << endl;
            cout << "Final Total: $" << (total - discount) << endl;
        }
        else
        {
            cout << "Final Total: $" << total << endl;
        }
        cout << "================================\n";
    }

    float getFinalTotal()
    {
        float total = 0;
        for (int i = 0; i < itemCount; i++)
        {
            total += items[i].getTotal();
        }
        
        if (total > 2000)
            return total * 0.85;
        else if (total > 1000)
            return total * 0.90;
        else
            return total;
    }

    void clearCart()
    {
        itemCount = 0;
    }

    int getItemCount()
    {
        return itemCount;
    }

    CartItem getItem(int i)
    {
        return items[i];
    }
};

// ===============================================
// ORDER CLASS WITH PROPER FILE HANDLING
// ===============================================
class Order
{
private:
    string filename;
    
public:
    Order()
    {
        filename = "orders.txt";
        // Create file if it doesn't exist
        ofstream file(filename.c_str(), ios::app);
        file.close();
    }
    
    void saveOrder(string user, float amount)
    {
        ofstream file(filename.c_str(), ios::app);
        if (file.is_open())
        {
            file << user << "|$" << amount << endl;
            file.close();
            cout << "Order placed successfully!\n";
        }
        else
        {
            cout << "Error: Cannot save order!\n";
        }
    }
    void viewOrders(string username)
{
    ifstream file(filename.c_str());

    cout<<"\n====== ORDER HISTORY ======\n";

    string line;

    bool found=false;

    while(getline(file,line))
    {
        int pos=line.find('|');

        string fileUser=
        line.substr(0,pos);

        if(fileUser==username)
        {
            cout<<line<<endl;
            found=true;
        }
    }

    if(!found)
    {
        cout<<"No orders found!\n";
    }

    file.close();
}
    void viewAllOrders()
    {
        ifstream file(filename.c_str());
        
        cout << "\n========== ALL ORDERS ==========\n";
        
        if (!file.is_open())
        {
            cout << "No orders found!\n";
            return;
        }
        
        string line;
        int count = 0;
        
        while(getline(file, line))
        {
            cout << ++count << ". " << line << endl;
        }
        
        if(count == 0)
            cout << "No orders placed yet!\n";
            
        file.close();
    }
};

// ===============================================
// FORWARD DECLARATION
// ===============================================
class Admin;

// ===============================================
// 3. INHERITANCE - CUSTOMER CLASS
// ===============================================
class Customer : public User
{
private:
    Cart cart;
    Order order;
    float walletBalance;
    Admin* adminPtr;

public:
    Customer()
    {
        walletBalance = 0;
        adminPtr = NULL;
    }
    
    void setAdminPtr(Admin* ptr)
    {
        adminPtr = ptr;
    }
    
    void login()
    {
        cout << "\n? Customer Logged In Successfully!\n";
        cout << "Welcome " << username << "!\n";
        cout << "Current Balance: $" << walletBalance << endl;
    }
    
    void viewProfile()
    {
        cout << "\n========== CUSTOMER PROFILE ==========\n";
        cout << "Name: " << username << endl;
        cout << "Wallet Balance: $" << walletBalance << endl;
        cout << "======================================\n";
    }
    
    void dashboard()
    {
        cout << "\n===== CUSTOMER DASHBOARD =====\n";
        cout << "Balance: $" << walletBalance << endl;
    }
    
    void addToCart(Product p)
    {
        cart.addProduct(p);
    }
    
    void viewCart()
    {
        cart.viewCart();
    }
    
    void removeFromCart(int productId)
    {
        cart.removeProduct(productId);
    }
    
    void viewAllProducts();
    
    void addProductToCart();
    
    void checkout();

    
    void addFunds()
    {
        float amount;
        cout << "Enter amount to add: $";
        cin >> amount;
        if(amount > 0)
        {
            walletBalance += amount;
            cout << "Balance updated! New balance: $" << walletBalance << endl;
        }
        else
        {
            cout << "Invalid amount!\n";
        }
    }
    
    void myOrders()
    {
        order.viewOrders(username);
    }
};

// ===============================================
// 3. INHERITANCE - ADMIN CLASS
// ===============================================
class Admin : public User
{
private:
    Product products[MAX_PRODUCTS];
    int productCount;
    string adminPassword;
    Order order;

public:
    Admin()
    {
        productCount = 0;
        adminPassword = "admin123";
        loadProductsFromFile();  // Load products when admin object is created
    }

    void login()
    {
        cout << "\n? Admin Logged In Successfully!\n";
        cout << "Welcome Administrator " << username << "!\n";
    }
    
    void viewProfile()
    {
        cout << "\n========== ADMIN PROFILE ==========\n";
        cout << "Username: " << username << endl;
        cout << "Role: Administrator" << endl;
        cout << "Products in Store: " << productCount << endl;
        cout << "===================================\n";
    }
    
    void dashboard()
    {
        cout << "\n===== ADMIN DASHBOARD =====\n";
        cout << "Total Products: " << productCount << endl;
    }

    bool checkPassword()
    {
        string pass;
        int attempts = 0;
        
        while(attempts < 5)
        {
            cout << "Enter Password (Attempt " << (attempts + 1) << "/5): ";
            cin >> pass;

            if (pass == adminPassword)
            {
                cout << "Access Granted!\n";
                return true;
            }
            else
            {
                attempts++;
                cout << "Wrong Password! ";
                if(attempts < 5)
                    cout << (5 - attempts) << " attempts left.\n";
                else
                    cout << "Access Denied!\n";
            }
        }
        return false;
    }
    
    // Save products to file
    void saveProductsToFile()
    {
        ofstream file("products.txt");
        if (file.is_open())
        {
            file << productCount << endl;
            for(int i = 0; i < productCount; i++)
            {
                file << products[i].getId() << endl;
                file << products[i].getName() << endl;
                file << products[i].getPrice() << endl;
                file << products[i].getStock() << endl;
            }
            file.close();
        }
    }
    
    // Load products from file
    void loadProductsFromFile()
    {
        ifstream file("products.txt");
        if (file.is_open())
        {
            file >> productCount;
            for(int i = 0; i < productCount; i++)
            {
                int id, stock;
                string name;
                float price;
                
                file >> id;
                file.ignore();
                getline(file, name);
                file >> price;
                file >> stock;
                
                products[i].setProduct(id, name, price, stock);
            }
            file.close();
        }
        else
        {
            productCount = 0;  // No products file exists yet
        }
    }

   void addProduct()
{
    if(productCount >= MAX_PRODUCTS)
    {
        cout<<"Store is full!\n";
        return;
    }

    int id, stock;
    string name;
    float price;

    cout << "\n--- ADD NEW PRODUCT ---\n";

    cout << "Enter Product ID: ";
    cin >> id;

    for(int i=0;i<productCount;i++)
    {
        if(products[i].getId()==id)
        {
            cout<<"Product ID already exists!\n";
            return;
        }
    }

    cin.ignore();

    cout<<"Enter Product Name: ";
    getline(cin,name);

    cout<<"Enter Price: $";
    cin>>price;

    cout<<"Enter Stock Quantity: ";
    cin>>stock;

    products[productCount].setProduct(
        id,
        name,
        price,
        stock
    );

    productCount++;

    saveProductsToFile();

    cout<<"\nProduct Added Successfully!\n";
}

    void viewProducts()
    {
        if(productCount == 0)
        {
            cout << "\nNo products available in store!\n";
            cout << "Please add products using option 1.\n";
            return;
        }
        
        cout << "\n========== ALL PRODUCTS ==========\n";
        cout << "Total Products: " << productCount << "\n\n";

        for (int i = 0; i < productCount; i++)
        {
            cout << i+1 << ". ";
            products[i].display();
        }
        cout << "==================================\n";
    }
    
    void updateStock()
    {
        int id, newStock;
        cout << "Enter Product ID: ";
        cin >> id;
        
        for(int i = 0; i < productCount; i++)
        {
            if(products[i].getId() == id)
            {
                cout << "Current stock: " << products[i].getStock() << endl;
                cout << "Enter new stock: ";
                cin >> newStock;
                products[i].setStock(newStock);
                saveProductsToFile();  // Save to file after update
                cout << "Stock updated successfully!\n";
                return;
            }
        }
        cout << "Product not found!\n";
    }
    
    void deleteProduct()
    {
        int id;
        cout << "Enter Product ID to delete: ";
        cin >> id;
        
        for(int i = 0; i < productCount; i++)
        {
            if(products[i].getId() == id)
            {
                for(int j = i; j < productCount - 1; j++)
                {
                    products[j] = products[j+1];
                }
                productCount--;
                saveProductsToFile();  // Save to file after delete
                cout << "Product deleted successfully!\n";
                return;
            }
        }
        cout << "Product not found!\n";
    }
    
    void viewAllOrders()
    {
        order.viewAllOrders();
    }

    Product* getProducts()
    {
        return products;
    }

    int getProductCount()
    {
        return productCount;
    }
    
    // Friend functions
    friend void Customer::viewAllProducts();
    friend void Customer::addProductToCart();
};

// ===============================================
// CUSTOMER METHODS IMPLEMENTATION
// ===============================================
void Customer::viewAllProducts()
{
    if(adminPtr == NULL)
    {
        cout << "\nError: Cannot access products!\n";
        return;
    }
    
    if(adminPtr->getProductCount() == 0)
    {
        cout << "\nNo products available in store!\n";
        cout << "Please contact admin to add products.\n";
        return;
    }
    
    cout << "\n========== ALL PRODUCTS ==========\n";
    cout << "Total Products: " << adminPtr->getProductCount() << "\n\n";

    for (int i = 0; i < adminPtr->getProductCount(); i++)
    {
        cout << i+1 << ". ";
        adminPtr->getProducts()[i].display();
    }
    cout << "==================================\n";
}

void Customer::addProductToCart()
{
    if(adminPtr==NULL)
    {
        cout<<"Error accessing products!\n";
        return;
    }

    if(adminPtr->getProductCount()==0)
    {
        cout<<"No products available!\n";
        return;
    }

    viewAllProducts();

    int id,qty;

    cout<<"\nEnter Product ID: ";
    cin>>id;

    cout<<"Enter Quantity: ";
    cin>>qty;

    Product* products=adminPtr->getProducts();

    bool found=false;

    for(int i=0;i<adminPtr->getProductCount();i++)
    {
        if(products[i].getId()==id)
        {
            found=true;

            if(products[i].getStock()<qty)
            {
                cout<<"Not enough stock available!\n";
                return;
            }

            for(int j=0;j<qty;j++)
            {
                addToCart(products[i]);
            }

            cout<<"Added successfully!\n";

            return;
        }
    }

    if(!found)
    {
        cout<<"Invalid Product ID!\n";
    }
}
void Customer::checkout()
{
    if(cart.getItemCount()==0)
    {
        cout<<"Cart is empty!\n";
        return;
    }

    float total=cart.getFinalTotal();

    cout<<"\n========== INVOICE ==========\n";

    cout<<"Customer: "<<username<<endl;

    for(int i=0;i<cart.getItemCount();i++)
    {
        CartItem item=cart.getItem(i);

        cout<<item.quantity
            <<"x "
            <<item.product.getName()
            <<" = $"
            <<item.getTotal()
            <<endl;
    }

    cout<<"-------------------\n";

    cout<<"Total: $"<<total<<endl;

    if(walletBalance>=total)
    {
        walletBalance-=total;

        Product* products=
        adminPtr->getProducts();

        for(int i=0;i<cart.getItemCount();i++)
        {
            CartItem item=
            cart.getItem(i);

            for(int j=0;
                j<adminPtr->getProductCount();
                j++)
            {
                if(products[j].getId()
                    ==
                    item.product.getId())
                {
                    products[j]
                    .reduceStock(
                        item.quantity
                    );
                }
            }
        }

        adminPtr
        ->saveProductsToFile();

        cout<<"Payment Successful!\n";

        cout<<"Remaining Balance: $"
            <<walletBalance
            <<endl;

        order.saveOrder(
            username,
            total
        );

        cart.clearCart();
    }
    else
    {
        cout<<"Insufficient Balance!\n";

        cout<<"Need $"
            <<total-walletBalance
            <<" more\n";
    }
}
void showUserDashboard(User* user)
{
    cout << "\n--- Displaying User Dashboard ---\n";
    user->dashboard();
    user->viewProfile();
}

// ===============================================
// MAIN FUNCTION WITH MENU NAVIGATION
// ===============================================
int main()
{
    int role;
    bool running = true;
    Admin admin;  // Single admin object that persists
    
    while(running)
    {
        clearScreen();
        showLogo();
        
        cout << "========== LOGIN SYSTEM ==========\n";
        cout << "1. Administrator Login\n";
        cout << "2. Customer Login\n";
        cout << "3. Exit Program\n";
        cout << "Choice: ";
        cin >> role;

        // ================= ADMIN SECTION =================
        if (role == 1)
        {
            clearScreen();
            showLogo();
            
            if (!admin.checkPassword())
            {
                cout << "\nToo many failed attempts!\n";
                waitForEnter();
                continue;
            }

            clearScreen();
            showLogo();
            admin.setUser("Admin");
            admin.login();
            
            bool adminRunning = true;
            int choice;
            
            while(adminRunning)
            {
                cout << "\n========== ADMIN MENU ==========\n";
                cout << "1. Add Product\n";
                cout << "2. View All Products\n";
                cout << "3. Update Product Stock\n";
                cout << "4. Delete Product\n";
                cout << "5. View Profile\n";
                cout << "6. View All Orders\n";
                cout << "7. Logout & Return to Main Menu\n";
                cout << "Choice: ";
                cin >> choice;
                
                clearScreen();
                showLogo();
                
                if (choice == 1)
                {
                    admin.addProduct();
                    waitForEnter();
                }
                else if (choice == 2)
                {
                    admin.viewProducts();
                    waitForEnter();
                }
                else if (choice == 3)
                {
                    admin.updateStock();
                    waitForEnter();
                }
                else if (choice == 4)
                {
                    admin.deleteProduct();
                    waitForEnter();
                }
                else if (choice == 5)
                {
                    admin.viewProfile();
                    waitForEnter();
                }
                else if (choice == 6)
                {
                    admin.viewAllOrders();
                    waitForEnter();
                }
                else if (choice == 7)
                {
                    cout << "Logging out...\n";
                    adminRunning = false;
                    waitForEnter();
                }
                else
                {
                    cout << "Invalid choice! Please try again.\n";
                    waitForEnter();
                }
            }
        }

        // ================= CUSTOMER SECTION =================
        else if(role == 2)
        {
            Customer customer;
            string name;
            
            // Pass the admin object pointer to customer
            customer.setAdminPtr(&admin);
            
            clearScreen();
            showLogo();
            
            cout << "Enter Your Name: ";
            cin >> name;
            customer.setUser(name);
            
            clearScreen();
            showLogo();
            customer.login();
            
            bool customerRunning = true;
            int choice;
            
            while(customerRunning)
            {
                cout << "\n========== CUSTOMER MENU ==========\n";
                cout << "1. View All Products\n";
                cout << "2. Add Product to Cart\n";
                cout << "3. View My Cart\n";
                cout << "4. Remove from Cart\n";
                cout << "5. Checkout & Pay\n";
                cout << "6. My Order History\n";
                cout << "7. Add Money to Wallet\n";
                cout << "8. View Profile\n";
                cout << "9. Logout & Return to Main Menu\n";
                cout << "Choice: ";
                cin >> choice;
                
                clearScreen();
                showLogo();
                
                if (choice == 1)
                {
                    customer.viewAllProducts();
                    waitForEnter();
                }
                else if (choice == 2)
                {
                    customer.addProductToCart();
                    waitForEnter();
                }
                else if (choice == 3)
                {
                    customer.viewCart();
                    waitForEnter();
                }
                else if (choice == 4)
                {
                    int id;
                    cout << "Enter Product ID to remove: ";
                    cin >> id;
                    customer.removeFromCart(id);
                    waitForEnter();
                }
                else if (choice == 5)
                {
                    customer.checkout();
                    waitForEnter();
                }
                else if (choice == 6)
                {
                    customer.myOrders();
                    waitForEnter();
                }
                else if (choice == 7)
                {
                    customer.addFunds();
                    waitForEnter();
                }
                else if (choice == 8)
                {
                    customer.viewProfile();
                    waitForEnter();
                }
                else if (choice == 9)
                {
                    cout << "Logging out... Goodbye " << customer.getUser() << "!\n";
                    customerRunning = false;
                    waitForEnter();
                }
                else
                {
                    cout << "Invalid choice! Please try again.\n";
                    waitForEnter();
                }
            }
        }
        else if(role == 3)
        {
            clearScreen();
            showLogo();
            cout << "\nThank you for using Online Shopping System!\n";
            cout << "Goodbye!\n\n";
            running = false;
            break;
        }
        else
        {
            cout << "\nInvalid choice! Please try again.\n";
            waitForEnter();
        }
    }
    
    return 0;
}
