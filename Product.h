#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>

class Product {
public:
    unsigned int id; 
    std::string name;
    std::string type;
    float basePrice;  
    float discount;   

    Product() : id(0), basePrice(0), discount(0) {}

    Product(unsigned int i, std::string n, std::string t, float bp, float d)
        : id(i), name(n), type(t), basePrice(bp), discount(d) {}

    float getSalePrice() const {
        return basePrice * (1.0f - discount / 100.0f);
    }
};

#endif