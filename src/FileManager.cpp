#include "FileManager.h"
#include "Customer.h"
#include "Admin.h"
#include "CartItem.h"
#include "Exceptions.h"
#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;

void FileManager::saveUsers(const vector<User*>& users) {
    ofstream outFile("data/users.txt");
    if (!outFile.is_open()) {
        throw ShopException("Failed to open data/users.txt for writing.");
    }

    for (const User* user : users) {
        if (user == nullptr) {
            continue;
        }
        outFile << user->getRole() << "|"
                << user->getUserID() << "|"
                << user->getName() << "|"
                << user->getEmail() << "|"
                << user->getPasswordHash() << "\n";
    }
}

vector<User*> FileManager::loadUsers() {
    vector<User*> users;
    ifstream inFile("data/users.txt");
    if (!inFile.is_open()) {
        return users;
    }

    string line;
    while (getline(inFile, line)) {
        if (line.empty()) {
            continue;
        }

        stringstream ss(line);
        string role, userID, name, email, passwordHash;

        if (!getline(ss, role, '|') ||
            !getline(ss, userID, '|') ||
            !getline(ss, name, '|') ||
            !getline(ss, email, '|') ||
            !getline(ss, passwordHash)) {
            continue;
        }

        if (role == "Admin" || role == "admin") {
            users.push_back(new Admin(userID, name, email, passwordHash));
        } else {
            users.push_back(new Customer(userID, name, email, passwordHash));
        }
    }

    return users;
}

void FileManager::saveProducts(const vector<Product>& products) {
    ofstream outFile("data/products.txt");
    if (!outFile.is_open()) {
        throw ShopException("Failed to open data/products.txt for writing.");
    }

    for (const Product& prod : products) {
        outFile << prod.getProductID() << "|"
                << prod.getName() << "|"
                << prod.getPrice() << "|"
                << prod.getQuantity() << "\n";
    }
}

vector<Product> FileManager::loadProducts() {
    vector<Product> products;
    ifstream inFile("data/products.txt");
    if (!inFile.is_open()) {
        return products;
    }

    string line;
    while (getline(inFile, line)) {
        if (line.empty()) {
            continue;
        }

        stringstream ss(line);
        string id, name, priceStr, qtyStr;

        if (!getline(ss, id, '|') ||
            !getline(ss, name, '|') ||
            !getline(ss, priceStr, '|') ||
            !getline(ss, qtyStr)) {
            continue;
        }

        products.emplace_back(id, name, stod(priceStr), stoi(qtyStr));
    }

    return products;
}

void FileManager::saveOrders(const vector<Order>& orders) {
    ofstream outFile("data/orders.txt");
    if (!outFile.is_open()) {
        throw ShopException("Failed to open data/orders.txt for writing.");
    }

    for (const Order& order : orders) {
        outFile << order.getOrderID() << "|"
                << order.getCustomerID() << "|"
                << order.getStatus() << "|"
                << order.getTotalAmount() << "|"
                << order.getOrderItems().size() << "\n";

        for (const CartItem& item : order.getOrderItems()) {
            outFile << item.getProductID() << "|"
                    << item.getProductName() << "|"
                    << item.getUnitPrice() << "|"
                    << item.getQuantity() << "\n";
        }
    }
}

vector<Order> FileManager::loadOrders() {
    vector<Order> orders;
    ifstream inFile("data/orders.txt");
    if (!inFile.is_open()) {
        return orders;
    }

    string line;
    while (getline(inFile, line)) {
        if (line.empty()) {
            continue;
        }

        stringstream ss(line);
        string orderID, customerID, status, totalStr, countStr;

        if (!getline(ss, orderID, '|') ||
            !getline(ss, customerID, '|') ||
            !getline(ss, status, '|') ||
            !getline(ss, totalStr, '|') ||
            !getline(ss, countStr)) {
            continue;
        }

        int itemCount = stoi(countStr);
        vector<CartItem> items;

        for (int i = 0; i < itemCount; ++i) {
            string itemLine;
            if (!getline(inFile, itemLine)) {
                break;
            }
            stringstream itemSS(itemLine);
            string prodID, prodName, priceStr, qtyStr;
            if (!getline(itemSS, prodID, '|') ||
                !getline(itemSS, prodName, '|') ||
                !getline(itemSS, priceStr, '|') ||
                !getline(itemSS, qtyStr)) {
                break;
            }
            items.emplace_back(prodID, prodName, stod(priceStr), stoi(qtyStr));
        }

        orders.emplace_back(orderID, customerID, items, status);
    }

    return orders;
}