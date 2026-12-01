#ifndef CART_ITEM_H
#define CART_ITEM_H

#include <string>

using namespace std;

class CartItem {
private:
    string productID;
    string productName;
    double unitPrice;
    int quantity;

public:
    CartItem() = default;
    CartItem(const string& id, const string& name,
             double price, int qty = 1);

    const string& getProductID() const;
    const string& getProductName() const;
    double getUnitPrice() const;
    int getQuantity() const;
    double getSubtotal() const;
};

#endif // CART_ITEM_H