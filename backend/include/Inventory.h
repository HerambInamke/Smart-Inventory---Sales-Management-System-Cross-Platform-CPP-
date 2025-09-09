#ifndef INVENTORY_H
#define INVENTORY_H

#include <vector>
#include <string>
#include "Product.h"
using namespace std;

class Inventory {
private:
    vector<Product> products;

public:
    void addProduct(const Product& p);
    void removeProduct(int id);
    void updateStock(int id, int quantity);
    Product* findProduct(int id);
    vector<Product> getAllProducts() const;

    void loadFromFile(const string& filename);
    void saveToFile(const string& filename);
};

#endif
