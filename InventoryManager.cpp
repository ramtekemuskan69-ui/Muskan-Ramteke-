#include "InventoryManager.hpp"
#include <algorithm>
#include <iostream>
#include <iomanip>
#include <cstring>

InventoryManager::InventoryManager() {}

bool InventoryManager::addItem(int id, const std::string& name, int quantity, float price) {
    Item item;
    item.id = id;
    item.quantity = quantity;
    item.price = price;
    item.is_deleted = 0;
    strncpy(item.name, name.c_str(), MAX_NAME_LEN - 1);
    item.name[MAX_NAME_LEN - 1] = '\0';

    return add_item(&item) == 1;
}

bool InventoryManager::viewItem(int id) {
    Item out;
    if (get_item(id, &out) == 1) {
        printItem(out);
        return true;
    }
    std::cout << "  [!] Item with ID " << id << " not found.\n";
    return false;
}

bool InventoryManager::updateItem(int id, const std::string& name, int quantity, float price) {
    Item updated;
    updated.id = id;
    updated.quantity = quantity;
    updated.price = price;
    updated.is_deleted = 0;
    strncpy(updated.name, name.c_str(), MAX_NAME_LEN - 1);
    updated.name[MAX_NAME_LEN - 1] = '\0';

    return update_item(id, &updated) == 1;
}

bool InventoryManager::deleteItem(int id) {
    return delete_item(id) == 1;
}

void InventoryManager::listAll(SortOrder order) {
    Item buffer[512];
    int count = list_items(buffer, 512);

    if (count == 0) {
        std::cout << "  [i] No items in inventory.\n";
        return;
    }

    // Use std::vector (STL element 1)
    std::vector<Item> items(buffer, buffer + count);

    // Use std::sort (STL element 2)
    if (order == SortOrder::BY_NAME) {
        std::sort(items.begin(), items.end(), [](const Item& a, const Item& b) {
            return std::string(a.name) < std::string(b.name);
        });
    } else {
        std::sort(items.begin(), items.end(), [](const Item& a, const Item& b) {
            return a.id < b.id;
        });
    }

    std::cout << "\n  " << std::string(62, '-') << "\n";
    std::cout << "  " << std::left
              << std::setw(6)  << "ID"
              << std::setw(22) << "Name"
              << std::setw(10) << "Quantity"
              << std::setw(10) << "Price"
              << "\n";
    std::cout << "  " << std::string(62, '-') << "\n";

    for (const auto& item : items) {
        std::cout << "  "
                  << std::setw(6)  << item.id
                  << std::setw(22) << item.name
                  << std::setw(10) << item.quantity
                  << "$" << std::fixed << std::setprecision(2) << item.price
                  << "\n";
    }
    std::cout << "  " << std::string(62, '-') << "\n";
    std::cout << "  Total active items: " << count << "\n\n";
}

void InventoryManager::printItem(const Item& item) {
    std::cout << "\n  " << std::string(40, '-') << "\n";
    std::cout << "  ID       : " << item.id << "\n";
    std::cout << "  Name     : " << item.name << "\n";
    std::cout << "  Quantity : " << item.quantity << "\n";
    std::cout << "  Price    : $" << std::fixed << std::setprecision(2) << item.price << "\n";
    std::cout << "  " << std::string(40, '-') << "\n\n";
}
