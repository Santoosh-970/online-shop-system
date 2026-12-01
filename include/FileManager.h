#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include "User.h"
#include "Product.h"
#include "Order.h"
#include <string>
#include <vector>

using namespace std;

class FileManager {
public:
    static void saveUsers(const vector<User*>& users);
    static vector<User*> loadUsers();

    static void saveProducts(const vector<Product>& products);
    static vector<Product> loadProducts();

    static void saveOrders(const vector<Order>& orders);
    static vector<Order> loadOrders();
};

#endif // FILE_MANAGER_H