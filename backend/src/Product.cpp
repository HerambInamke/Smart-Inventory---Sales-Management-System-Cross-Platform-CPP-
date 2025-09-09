#include "Product.h"
#include <sstream>
#include <stdexcept>

Product::Product(int id, string name, double price, int quantity) {
    if(price < 0 || quantity < 0) throw invalid_argument("Price/Quantity cannot be negative");
    this->id = id;
    this->name = name;
    this->price = price;
    this->quantity = quantity;
}

int Product::getId() const { return id; }
string Product::getName() const { return name; }
double Product::getPrice() const { return price; }
int Product::getQuantity() const { return quantity; }

void Product::setPrice(double price) { 
    if(price < 0) throw invalid_argument("Price cannot be negative");
    this->price = price; 
}

void Product::setQuantity(int quantity) { 
    if(quantity < 0) throw invalid_argument("Quantity cannot be negative");
    this->quantity = quantity; 
}

string Product::serialize() const {
    stringstream ss;
    ss << id << "," << name << "," << price << "," << quantity;
    return ss.str();
}
