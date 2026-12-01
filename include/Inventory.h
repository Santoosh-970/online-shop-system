#ifndef INVENTORY_H
#define INVENTORY_H

#include "Product.h"
#include <string>
#include <vector>

using namespace std;

class Inventory {
private:
    vector<Product> products;

    int findIndexByID(const string& id) const;

public:
    Inventory() = default;

    void addProduct(const string& id, const string& name, double price, int qty);
    void addProduct(const Product& product);
    void removeProduct(const string& id);
    void updateStock(const string& id, int qty);
    void reduceStock(const string& id, int qty);
    void displayAllProducts() const;

    Product getProduct(const string& id) const;
    bool hasProduct(const string& id) const;
    const vector<Product>& getProducts() const;
    void setProducts(const vector<Product>& productList);
};

#endif // INVENTORY_H