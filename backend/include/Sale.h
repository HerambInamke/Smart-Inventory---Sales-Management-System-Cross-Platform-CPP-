#ifndef SALE_H
#define SALE_H

#include "Inventory.h"
#include <stdexcept>

class Sale {
public:
    static void processSale(Inventory &inventory, int productId, int quantity) {
        Product* p = inventory.findProduct(productId);
        if(!p) throw std::runtime_error("Product not found");
        if(quantity > p->getQuantity()) throw std::runtime_error("Insufficient stock");
        p->setQuantity(p->getQuantity() - quantity);
    }
};

#endif
