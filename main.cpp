#include "Admin.h"
#include "AuthManager.h"
#include "Customer.h"
#include "Exceptions.h"
#include "FileManager.h"
#include "Inventory.h"
#include "Order.h"
#include "Product.h"
#include "ShoppingCart.h"
#include "User.h"

#include <system_error>
#include <filesystem>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

using namespace std;

namespace {

void clearInputStream() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

bool readIntChoice(int& outChoice) {
    if (cin >> outChoice) {
        return true;
    }
    if (cin.eof()) {
        return false;
    }
    clearInputStream();
    cout << "Invalid input. Please enter a number.\n";
    outChoice = -1;
    return true;
}

void ensureDataDirectory() {
    error_code ec;
    filesystem::create_directories("data", ec);
}

void runCustomerSession(Customer* customer, Inventory& inv, vector<Order>& orders) {
    while (true) {
        cout << "\n========================================\n";
        cout << "   CUSTOMER MENU - Welcome, " << customer->getName() << "\n";
        cout << "========================================\n";
        cout << "1. Browse Products\n";
        cout << "2. Add Product to Cart\n";
        cout << "3. Remove Product from Cart\n";
        cout << "4. View Cart\n";
        cout << "5. Place Order\n";
        cout << "6. View Order History\n";
        cout << "0. Logout\n";
        cout << "========================================\n";
        cout << "Enter choice: ";

        int choice = -1;
        if (!readIntChoice(choice)) {
            break;
        }
        if (choice == -1) {
            continue;
        }

        if (choice == 0) {
            cout << "Logging out...\n";
            break;
        }

        try {
            if (choice == 1) {
                customer->browseProducts(inv);
            } else if (choice == 2) {
                string prodID;
                int qty = 0;
                inv.displayAllProducts();
                cout << "Enter Product ID to add: ";
                cin >> prodID;
                cout << "Enter Quantity: ";
                if (!(cin >> qty) || qty <= 0) {
                    clearInputStream();
                    cout << "Invalid quantity.\n";
                    continue;
                }
                Product prod = inv.getProduct(prodID);
                customer->addToCart(prod, qty);
                cout << "Added to cart.\n";
            } else if (choice == 3) {
                string prodID;
                cout << "Enter Product ID to remove from cart: ";
                cin >> prodID;
                customer->removeFromCart(prodID);
                cout << "Removed from cart (if present).\n";
            } else if (choice == 4) {
                customer->getCart().displayCart();
            } else if (choice == 5) {
                Order createdOrder = customer->placeOrder(inv);
                orders.push_back(createdOrder);
                FileManager::saveProducts(inv.getProducts());
                FileManager::saveOrders(orders);
                cout << "Order placed successfully!\n";
                createdOrder.displayOrder();
            } else if (choice == 6) {
                bool foundAny = false;
                for (const Order& ord : orders) {
                    if (ord.getCustomerID() == customer->getUserID()) {
                        ord.displayOrder();
                        foundAny = true;
                    }
                }
                if (!foundAny) {
                    cout << "No past orders found for your account.\n";
                }
            } else {
                cout << "Invalid choice. Try again.\n";
            }
        } catch (const ShopException& e) {
            cout << "[Error] " << e.what() << "\n";
        } catch (const exception& e) {
            cout << "[Unexpected Error] " << e.what() << "\n";
        }
    }
}

void runAdminSession(Admin* admin, Inventory& inv) {
    while (true) {
        cout << "\n========================================\n";
        cout << "     ADMIN MENU - " << admin->getName() << "\n";
        cout << "========================================\n";
        cout << "1. Add Product\n";
        cout << "2. Remove Product\n";
        cout << "3. Update Stock\n";
        cout << "4. View Inventory\n";
        cout << "0. Logout\n";
        cout << "========================================\n";
        cout << "Enter choice: ";

        int choice = -1;
        if (!readIntChoice(choice)) {
            break;
        }
        if (choice == -1) {
            continue;
        }

        if (choice == 0) {
            cout << "Logging out...\n";
            break;
        }

        try {
            if (choice == 1) {
                admin->addProduct(inv);
                FileManager::saveProducts(inv.getProducts());
                cout << "Product saved to inventory.\n";
            } else if (choice == 2) {
                string prodID;
                cout << "Enter Product ID to remove: ";
                cin >> prodID;
                admin->removeProduct(inv, prodID);
                FileManager::saveProducts(inv.getProducts());
                cout << "Product removed.\n";
            } else if (choice == 3) {
                string prodID;
                int qty = 0;
                cout << "Enter Product ID to update stock: ";
                cin >> prodID;
                cout << "Enter New Stock Quantity: ";
                if (!(cin >> qty) || qty < 0) {
                    clearInputStream();
                    cout << "Invalid quantity.\n";
                    continue;
                }
                admin->updateStock(inv, prodID, qty);
                FileManager::saveProducts(inv.getProducts());
                cout << "Stock updated.\n";
            } else if (choice == 4) {
                admin->viewInventory(inv);
            } else {
                cout << "Invalid choice. Try again.\n";
            }
        } catch (const ShopException& e) {
            cout << "[Error] " << e.what() << "\n";
        } catch (const exception& e) {
            cout << "[Unexpected Error] " << e.what() << "\n";
        }
    }
}

} // namespace

int main() {
    ensureDataDirectory();

    AuthManager auth;
    auth.loadUsers();

    Inventory inventory;
    inventory.setProducts(FileManager::loadProducts());

    vector<Order> orders = FileManager::loadOrders();

    while (true) {
        cout << "\n========================================\n";
        cout << "    ONLINE SHOP & INVENTORY SYSTEM      \n";
        cout << "========================================\n";
        cout << "1. Sign Up\n";
        cout << "2. Login\n";
        cout << "0. Exit\n";
        cout << "========================================\n";
        cout << "Enter choice: ";

        int choice = -1;
        if (!readIntChoice(choice)) {
            break;
        }
        if (choice == -1) {
            continue;
        }

        try {
            if (choice == 0) {
                FileManager::saveProducts(inventory.getProducts());
                FileManager::saveOrders(orders);
                auth.saveUsers();
                cout << "Data saved. Goodbye!\n";
                break;
            } else if (choice == 1) {
                if (auth.signUp()) {
                    cout << "Registration successful!\n";
                } else {
                    cout << "Registration failed.\n";
                }
            } else if (choice == 2) {
                User* loggedInUser = auth.login();
                if (loggedInUser == nullptr) {
                    throw AuthenticationException("Invalid email or password.");
                }

                cout << "\nLogged in as " << loggedInUser->getName()
                     << " (" << loggedInUser->getRole() << ")\n";

                if (loggedInUser->getRole() == "Admin" || loggedInUser->getRole() == "admin") {
                    Admin* adminPtr = dynamic_cast<Admin*>(loggedInUser);
                    if (adminPtr != nullptr) {
                        runAdminSession(adminPtr, inventory);
                    }
                } else {
                    Customer* customerPtr = dynamic_cast<Customer*>(loggedInUser);
                    if (customerPtr != nullptr) {
                        runCustomerSession(customerPtr, inventory, orders);
                    }
                }

                auth.logout();
            } else {
                cout << "Invalid choice. Try again.\n";
            }
        } catch (const ShopException& e) {
            cout << "[Error] " << e.what() << "\n";
        } catch (const exception& e) {
            cout << "[Unexpected Error] " << e.what() << "\n";
        }
    }

    return 0;
}