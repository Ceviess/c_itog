#include "Database.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <algorithm>

using namespace std;

void Database::loadFromFile(const string& filename) {
    ifstream in(filename);
    if (!in) {
        cout << "Ошибка открытия файла!" << endl;
        return;
    }
    products.clear();
    unsigned int id;
    string name, type;
    float bp, d;
    while (in >> id >> name >> type >> bp >> d) {
        products.push_back(Product(id, name, type, bp, d));
    }
    in.close();
    cout << "Загружено записей: " << products.size() << endl;
}

void Database::saveToFile(const string& filename) {
    ofstream out(filename);
    for (const auto& p : products) {
        out << p.id << " " << p.name << " " << p.type << " " 
            << p.basePrice << " " << p.discount << endl;
    }
    out.close();
    cout << "БД сохранена." << endl;
}

void Database::displayAll() const {
    cout << setw(5) << "№" << setw(10) << "Код" << setw(15) << "Название" 
         << setw(15) << "Тип" << setw(10) << "База" << setw(10) << "Скидка" 
         << setw(12) << "Итог" << endl;
    for (size_t i = 0; i < products.size(); ++i) {
        cout << setw(5) << i << setw(10) << products[i].id << setw(15) << products[i].name 
             << setw(15) << products[i].type << setw(10) << products[i].basePrice 
             << setw(10) << products[i].discount << setw(12) << products[i].getSalePrice() << endl;
    }
}

void Database::addRecord() {
    unsigned int id;
    string name, type;
    float bp, d;
    cout << "Введите Код, Название, Тип, Базовую цену, Скидку: ";
    cin >> id >> name >> type >> bp >> d;
    products.push_back(Product(id, name, type, bp, d));
}

void Database::deleteRecord(int index) {
    if (index >= 0 && index < products.size()) {
        products.erase(products.begin() + index);
        cout << "Запись удалена." << endl;
    } else {
        cout << "Неверный индекс!" << endl;
    }
}

void Database::sortById() {
    sort(products.begin(), products.end(), [](const Product& a, const Product& b) {
        return a.id < b.id;
    });
    cout << "Сортировка выполнена." << endl;
}

void Database::searchById(unsigned int id) const {
    for (const auto& p : products) {
        if (p.id == id) {
            cout << "Найдено: " << p.name << " (" << p.type << ") - " << p.getSalePrice() << endl;
            return;
        }
    }
    cout << "Запись не найдена." << endl;
}

void Database::filterByPriceRange(float minP, float maxP) const {
    for (const auto& p : products) {
        if (p.basePrice >= minP && p.basePrice <= maxP) {
            cout << p.name << ": " << p.basePrice << endl;
        }
    }
}

void Database::applyExtraDiscount(const string& type, float extraP) {
    for (auto& p : products) {
        if (p.type == type) {
            p.discount += extraP;
        }
    }
}

void Database::removeCheapItems(float threshold) {
    for (auto it = products.begin(); it != products.end(); ) {
        if (it->getSalePrice() < threshold) {
            it = products.erase(it);
        } else {
            ++it;
        }
    }
}