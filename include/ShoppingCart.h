#pragma once

#include <iostream>
#include <string>
#include <vector>
#include "CartItem.h"

class ShoppingCart {
private:
    std::vector<CartItem> items;

public:
    void addItem(const CartItem& item) {
        items.push_back(item);
    }

    void removeItem(const std::string& productID) {
        for (auto it = items.begin(); it != items.end(); ) {
            if (it->getProductID() == productID) {
                it = items.erase(it);
            } else {
                ++it;
            }
        }
    }

    double calculateTotal() const {
        double total = 0.0;
        for (const CartItem& item : items) {
            total += item.getSubtotal();
        }
        return total;
    }

    void displayCart() const {
        if (isEmpty()) {
            std::cout << "Your cart is empty.\n";
            return;
        }

        for (const CartItem& item : items) {
            std::cout << item.getProductName()
                      << " x " << item.getQuantity()
                      << " = " << item.getSubtotal() << '\n';
        }
        std::cout << "Total: " << calculateTotal() << '\n';
    }

    void clearCart() {
        items.clear();
    }

    bool isEmpty() const {
        return items.empty();
    }

    const std::vector<CartItem>& getItems() const {
        return items;
    }
};