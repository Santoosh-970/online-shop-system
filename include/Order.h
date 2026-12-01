#ifndef ORDER_H
#define ORDER_H

#include "CartItem.h"
#include <string>
#include <vector>

using namespace std;

class Order {
private:
    string orderID;
    string customerID;
    vector<CartItem> orderItems;
    double totalAmount;
    string status;

public:
    Order() = default;
    Order(const string& orderID,
          const string& customerID,
          const vector<CartItem>& orderItems,
          const string& status = "Confirmed");

    double calculateTotal() const;
    void displayOrder() const;
    string getOrderID() const;

    const string& getCustomerID() const;
    const vector<CartItem>& getOrderItems() const;
    double getTotalAmount() const;
    const string& getStatus() const;
};

#endif // ORDER_H