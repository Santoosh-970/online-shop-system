#include "CartItem.h"

using namespace std;

CartItem::CartItem(const string& id, const string& name,
                   double price, int qty)
    : productID(id), productName(name), unitPrice(price), quantity(qty) {}

const string& CartItem::getProductID() const {
    return productID;
}

const string& CartItem::getProductName() const {
    return productName;
}

double CartItem::getUnitPrice() const {
    return unitPrice;
}

int CartItem::getQuantity() const {
    return quantity;
}

double CartItem::getSubtotal() const {
    return unitPrice * quantity;
}