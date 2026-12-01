#include "Inventory.h"
#include "Exceptions.h"
#include <iostream>

using namespace std;

int Inventory::findIndexByID(const string& id) const {
    for (size_t i = 0; i < products.size(); ++i) {
        if (products[i].getProductID() == id) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

void Inventory::addProduct(const string& id, const string& name, double price, int qty) {
    int idx = findIndexByID(id);
    if (idx != -1) {
        products[idx].setPrice(price);
        products[idx].setQuantity(products[idx].getQuantity() + qty);
        return;
    }
    products.emplace_back(id, name, price, qty);
}

void Inventory::addProduct(const Product& product) {
    addProduct(product.getProductID(),
               product.getName(),
               product.getPrice(),
               product.getQuantity());
}

void Inventory::removeProduct(const string& id) {
    int idx = findIndexByID(id);
    if (idx == -1) {
        throw ProductNotFoundException("Product ID '" + id + "' not found.");
    }
    products.erase(products.begin() + idx);
}

void Inventory::updateStock(const string& id, int qty) {
    int idx = findIndexByID(id);
    if (idx == -1) {
        throw ProductNotFoundException("Product ID '" + id + "' not found.");
    }
    if (qty < 0) {
        throw InsufficientStockException("Stock quantity cannot be negative for ID '" + id + "'.");
    }
    products[idx].setQuantity(qty);
}

void Inventory::reduceStock(const string& id, int qty) {
    int idx = findIndexByID(id);
    if (idx == -1) {
        throw ProductNotFoundException("Product ID '" + id + "' not found.");
    }
    int currentQty = products[idx].getQuantity();
    if (qty <= 0 || currentQty < qty) {
        throw InsufficientStockException("Insufficient stock for Product ID '" + id + "'.");
    }
    products[idx].setQuantity(currentQty - qty);
}

void Inventory::displayAllProducts() const {
    cout << "\n========================================\n";
    cout << "               INVENTORY                \n";
    cout << "========================================\n";

    if (products.empty()) {
        cout << "No products available in inventory.\n";
        cout << "========================================\n";
        return;
    }

    for (const Product& prod : products) {
        prod.displayProduct();
    }
    cout << "========================================\n";
}

Product Inventory::getProduct(const string& id) const {
    int idx = findIndexByID(id);
    if (idx == -1) {
        throw ProductNotFoundException("Product ID '" + id + "' not found.");
    }
    return products[idx];
}

bool Inventory::hasProduct(const string& id) const {
    return findIndexByID(id) != -1;
}

const vector<Product>& Inventory::getProducts() const {
    return products;
}

void Inventory::setProducts(const vector<Product>& productList) {
    products = productList;
}