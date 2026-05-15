#include <iostream>
#include "Database.h"

using namespace std;

void printMenu() {
    cout << "\n--- МЕНЮ БД ---" << endl;
    cout << "1. Загрузить из файла" << endl;
    cout << "2. Просмотр таблицы" << endl;
    cout << "3. Добавить запись" << endl;
    cout << "4. Удалить запись по номеру" << endl;
    cout << "5. Сохранить в файл" << endl;
    cout << "6. Сортировать по Коду" << endl;
    cout << "7. Поиск по Коду" << endl;
    cout << "8. Выборка по диапазону базовой цены" << endl;
    cout << "9. Акция (доп. скидка на тип)" << endl;
    cout << "10. Удалить товары дешевле P" << endl;
    cout << "0. Выход" << endl;
    cout << "Выбор: ";
}

int main() {
    setlocale(LC_ALL, "Russian");
    Database db;
    int choice;
    string filename = "database.txt";

    do {
        printMenu();
        cin >> choice;

        switch (choice) {
            case 1: db.loadFromFile(filename); break;
            case 2: db.displayAll(); break;
            case 3: db.addRecord(); break;
            case 4: {
                int idx;
                cout << "Введите номер: "; cin >> idx;
                db.deleteRecord(idx);
                break;
            }
            case 5: db.saveToFile(filename); break;
            case 6: db.sortById(); break;
            case 7: {
                unsigned int id;
                cout << "Введите код: "; cin >> id;
                db.searchById(id);
                break;
            }
            case 8: {
                float minP, maxP;
                cout << "Введите диапазон (мин макс): "; cin >> minP >> maxP;
                db.filterByPriceRange(minP, maxP);
                break;
            }
            case 9: {
                string type; float p;
                cout << "Введите тип и % доп. скидки: "; cin >> type >> p;
                db.applyExtraDiscount(type, p);
                break;
            }
            case 10: {
                float threshold;
                cout << "Введите порог цены P: "; cin >> threshold;
                db.removeCheapItems(threshold);
                break;
            }
        }
    } while (choice != 0);

    return 0;
}