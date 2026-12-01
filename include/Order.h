#pragma once

#include <iostream>
#include <string>
#include <vector>
#include "ShoppingCart.h"

class Order {
private:
    std::string orderID;
    std::string customerID;
    std::vector<CartItem> orderItems;
    double totalAmount;
    std::string status;

public:
    Order(const std::string& id, const std::string& customer,
          const ShoppingCart& cart)
        : orderID(id),
          customerID(customer),
          orderItems(cart.getItems()),
          totalAmount(cart.calculateTotal()),
          status("Pending") {
    }

    double calculateTotal() const {
        return totalAmount;
    }

    const std::string& getOrderID() const {
        return orderID;
    }

    void displayOrder() const {
        std::cout << "Order ID: " << orderID << '\n';
        std::cout << "Customer ID: " << customerID << '\n';
        std::cout << "Status: " << status << '\n';

        for (const CartItem& item : orderItems) {
            std::cout << item.getProductName()
                      << " x " << item.getQuantity()
                      << " = " << item.getSubtotal() << '\n';
        }

        std::cout << "Total: " << calculateTotal() << '\n';
    }
};