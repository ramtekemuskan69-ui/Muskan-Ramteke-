#ifndef INVENTORY_MANAGER_HPP
#define INVENTORY_MANAGER_HPP

#include <string>
#include <vector>
#include <algorithm>
#include "inventory.h"

enum class SortOrder { BY_ID, BY_NAME };

class InventoryManager {
public:
    InventoryManager();

    bool addItem(int id, const std::string& name, int quantity, float price);
    bool viewItem(int id);
    bool updateItem(int id, const std::string& name, int quantity, float price);
    bool deleteItem(int id);
    void listAll(SortOrder order = SortOrder::BY_ID);

private:
    void printItem(const Item& item);
};

#endif // INVENTORY_MANAGER_HPP
