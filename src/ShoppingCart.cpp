#include "ShoppingCart.h"
#include <algorithm>
#include <iomanip>
#include <iostream>

using namespace std;

void ShoppingCart::addItem(const CartItem& item) {
    for (CartItem& existing : items) {
        if (existing.getProductID() == item.getProductID()) {
            int combinedQty = existing.getQuantity() + item.getQuantity();
            existing = CartItem(existing.getProductID(),
                                existing.getProductName(),
                                existing.getUnitPrice(),
                                combinedQty);
            return;
        }
    }
    items.push_back(item);
}

void ShoppingCart::removeItem(const string& prodID) {
    items.erase(
        remove_if(items.begin(), items.end(),
                  [&prodID](const CartItem& item) {
                      return item.getProductID() == prodID;
                  }),
        items.end());
}

double ShoppingCart::calculateTotal() const {
    double total = 0.0;
    for (const CartItem& item : items) {
        total += item.getSubtotal();
    }
    return total;
}

void ShoppingCart::displayCart() const {
    cout << "\n========================================\n";
    cout << "             SHOPPING CART              \n";
    cout << "========================================\n";

    if (items.empty()) {
        cout << "Your cart is currently empty.\n";
        cout << "========================================\n";
        return;
    }

    for (const CartItem& item : items) {
        cout << "- [" << item.getProductID() << "] "
             << item.getProductName()
             << " | Qty: " << item.getQuantity()
             << " | Unit: $" << fixed << setprecision(2) << item.getUnitPrice()
             << " | Subtotal: $" << fixed << setprecision(2) << item.getSubtotal()
             << "\n";
    }

    cout << "----------------------------------------\n";
    cout << "Total: $" << fixed << setprecision(2) << calculateTotal() << "\n";
    cout << "========================================\n";
}

void ShoppingCart::clearCart() {
    items.clear();
}

bool ShoppingCart::isEmpty() const {
    return items.empty();
}

const vector<CartItem>& ShoppingCart::getItems() const {
    return items;
}