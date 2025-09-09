#include "Inventory.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <algorithm>
#include <iostream>

void Inventory::addProduct(const Product& p) {
    if(findProduct(p.getId()) != nullptr) throw runtime_error("Product ID already exists");
    products.push_back(p);
}

void Inventory::removeProduct(int id) {
    auto it = remove_if(products.begin(), products.end(), [id](Product& p){ return p.getId() == id; });
    if(it == products.end()) throw runtime_error("Product not found");
    products.erase(it, products.end());
}

void Inventory::updateStock(int id, int quantity) {
    Product* p = findProduct(id);
    if(!p) throw runtime_error("Product not found");
    p->setQuantity(quantity);
}

Product* Inventory::findProduct(int id) {
    for(auto &p : products) {
        if(p.getId() == id) return &p;
    }
    return nullptr;
}

vector<Product> Inventory::getAllProducts() const {
    return products;
}

void Inventory::loadFromFile(const string& filename) {
    ifstream file(filename);
    if(!file) return; // File may not exist yet
    products.clear();
    string line;
    while(getline(file, line)) {
        stringstream ss(line);
        string idS, name, priceS, qtyS;
        getline(ss, idS, ','); getline(ss, name, ','); getline(ss, priceS, ','); getline(ss, qtyS, ',');
        Product p(stoi(idS), name, stod(priceS), stoi(qtyS));
        products.push_back(p);
    }
}

void Inventory::saveToFile(const string& filename) {
    ofstream file(filename);
    for(auto &p : products) {
        file << p.serialize() << "\n";
    }
}
