#ifndef SHOPPING_CART_H
#define SHOPPING_CART_H

#include "CartItem.h"
#include <string>
#include <vector>

using namespace std;

class ShoppingCart {
private:
    vector<CartItem> items;

public:
    ShoppingCart() = default;

    void addItem(const CartItem& item);
    void removeItem(const string& prodID);
    double calculateTotal() const;
    void displayCart() const;
    void clearCart();
    bool isEmpty() const;

    const vector<CartItem>& getItems() const;
};

#endif // SHOPPING_CART_H