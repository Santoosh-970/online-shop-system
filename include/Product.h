#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>

using namespace std;

class Product {
private:
    string productID;
    string name;
    double price;
    int quantity;

public:
    Product() = default;
    Product(const string& id, const string& prodName,
            double prodPrice, int qty);

    const string& getProductID() const;
    const string& getName() const;
    double getPrice() const;
    int getQuantity() const;

    void setPrice(double prodPrice);
    void setQuantity(int qty);
    void displayProduct() const;
};

#endif // PRODUCT_H