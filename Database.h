#ifndef DATABASE_H
#define DATABASE_H

#include "Product.h"
#include <vector>
#include <string>

class Database {
private:
    std::vector<Product> products;

public:
    void loadFromFile(const std::string& filename);
    void saveToFile(const std::string& filename);
    void displayAll() const;
    void addRecord();
    void deleteRecord(int index);
    void sortById();
    void searchById(unsigned int id) const;
    void filterByPriceRange(float minP, float maxP) const;
    void applyExtraDiscount(const std::string& type, float extraP);
    void removeCheapItems(float threshold);
};

#endif