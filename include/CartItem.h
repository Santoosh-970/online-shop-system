#pragma once

#include <string>

class CartItem {
private:
    std::string productID;
    std::string productName;
    double unitPrice;
    int quantity;

public:
    CartItem(const std::string& id, const std::string& name,
             double price, int qty = 1)
        : productID(id), productName(name), unitPrice(price), quantity(qty) {
    }

    const std::string& getProductID() const {
        return productID;
    }

    const std::string& getProductName() const {
        return productName;
    }

    int getQuantity() const {
        return quantity;
    }

    double getSubtotal() const {
        return unitPrice * quantity;
    }
};