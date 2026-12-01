#include "Order.h"
#include <iomanip>
#include <iostream>

using namespace std;

Order::Order(const string& orderID,
             const string& customerID,
             const vector<CartItem>& orderItems,
             const string& status)
    : orderID(orderID),
      customerID(customerID),
      orderItems(orderItems),
      totalAmount(0.0),
      status(status) {
    totalAmount = calculateTotal();
}

double Order::calculateTotal() const {
    double sum = 0.0;
    for (const CartItem& item : orderItems) {
        sum += item.getSubtotal();
    }
    return sum;
}

void Order::displayOrder() const {
    cout << "\n========================================\n";
    cout << "Order ID:    " << orderID << "\n";
    cout << "Customer ID: " << customerID << "\n";
    cout << "Status:      " << status << "\n";
    cout << "Items:\n";

    for (const CartItem& item : orderItems) {
        cout << "  - [" << item.getProductID() << "] "
             << item.getProductName()
             << " x" << item.getQuantity()
             << " ($" << fixed << setprecision(2) << item.getSubtotal() << ")\n";
    }

    cout << "Total Amount: $" << fixed << setprecision(2)
         << (totalAmount > 0.0 ? totalAmount : calculateTotal()) << "\n";
    cout << "========================================\n";
}

string Order::getOrderID() const {
    return orderID;
}

const string& Order::getCustomerID() const {
    return customerID;
}

const vector<CartItem>& Order::getOrderItems() const {
    return orderItems;
}

double Order::getTotalAmount() const {
    return totalAmount;
}

const string& Order::getStatus() const {
    return status;
}