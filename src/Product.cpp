#include "Product.h"
#include <iomanip>
#include <iostream>

using namespace std;

Product::Product(const string& id, const string& prodName,
                 double prodPrice, int qty)
    : productID(id), name(prodName), price(prodPrice), quantity(qty) {}

const string& Product::getProductID() const {
    return productID;
}

const string& Product::getName() const {
    return name;
}

double Product::getPrice() const {
    return price;
}

int Product::getQuantity() const {
    return quantity;
}

void Product::setPrice(double prodPrice) {
    price = prodPrice;
}

void Product::setQuantity(int qty) {
    quantity = qty;
}

void Product::displayProduct() const {
    cout << "[" << productID << "] " << name
         << " | Price: $" << fixed << setprecision(2) << price
         << " | Stock: " << quantity << "\n";
}