#include <iostream>
#include <string>
#include <limits>
#include "InventoryManager.hpp"

// ── Input helpers ──────────────────────────────────────────────────────────────

int readPositiveInt(const std::string& prompt) {
    int val;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val && val > 0) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return val;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "  [!] Invalid input. Must be a positive integer. Try again.\n";
    }
}

int readNonNegativeInt(const std::string& prompt) {
    int val;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val && val >= 0) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return val;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "  [!] Invalid input. Must be 0 or more. Try again.\n";
    }
}

float readNonNegativeFloat(const std::string& prompt) {
    float val;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val && val >= 0.0f) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return val;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "  [!] Invalid input. Must be 0 or more. Try again.\n";
    }
}

std::string readNonEmptyString(const std::string& prompt) {
    std::string val;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, val);
        if (!val.empty()) return val;
        std::cout << "  [!] Name must not be empty. Try again.\n";
    }
}

// ── Menu ───────────────────────────────────────────────────────────────────────

void printMenu() {
    std::cout << "\n  ╔══════════════════════════════╗\n";
    std::cout << "  ║   Hybrid Inventory Manager   ║\n";
    std::cout << "  ╠══════════════════════════════╣\n";
    std::cout << "  ║  1. Add item                 ║\n";
    std::cout << "  ║  2. View item                ║\n";
    std::cout << "  ║  3. Update item              ║\n";
    std::cout << "  ║  4. Delete item              ║\n";
    std::cout << "  ║  5. List all                 ║\n";
    std::cout << "  ║  6. Exit                     ║\n";
    std::cout << "  ╚══════════════════════════════╝\n";
    std::cout << "  Choice: ";
}

int main() {
    InventoryManager mgr;
    int choice;

    std::cout << "\n  Welcome to the Hybrid Inventory Manager!\n";
    std::cout << "  Data is persisted in: inventory.dat\n";

    while (true) {
        printMenu();

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "  [!] Please enter a number between 1 and 6.\n";
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (choice) {

        case 1: { // Add item
            std::cout << "\n  -- Add Item --\n";
            int id       = readPositiveInt("  ID       : ");
            std::string name = readNonEmptyString("  Name     : ");
            int qty      = readNonNegativeInt("  Quantity : ");
            float price  = readNonNegativeFloat("  Price    : ");

            if (mgr.addItem(id, name, qty, price))
                std::cout << "  [✓] Item added successfully.\n";
            else
                std::cout << "  [!] Failed to add item. Duplicate ID or file error.\n";
            break;
        }

        case 2: { // View item
            std::cout << "\n  -- View Item --\n";
            int id = readPositiveInt("  ID: ");
            mgr.viewItem(id);
            break;
        }

        case 3: { // Update item
            std::cout << "\n  -- Update Item --\n";
            int id       = readPositiveInt("  ID       : ");
            std::string name = readNonEmptyString("  New Name : ");
            int qty      = readNonNegativeInt("  New Qty  : ");
            float price  = readNonNegativeFloat("  New Price: ");

            if (mgr.updateItem(id, name, qty, price))
                std::cout << "  [✓] Item updated successfully.\n";
            else
                std::cout << "  [!] Item not found or already deleted.\n";
            break;
        }

        case 4: { // Delete item
            std::cout << "\n  -- Delete Item --\n";
            int id = readPositiveInt("  ID: ");
            if (mgr.deleteItem(id))
                std::cout << "  [✓] Item soft-deleted (hidden from views).\n";
            else
                std::cout << "  [!] Item not found or already deleted.\n";
            break;
        }

        case 5: { // List all
            std::cout << "\n  -- List All Items --\n";
            std::cout << "  Sort by: (1) ID  (2) Name  > ";
            int sortChoice;
            if (std::cin >> sortChoice) {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            } else {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                sortChoice = 1;
            }
            SortOrder order = (sortChoice == 2) ? SortOrder::BY_NAME : SortOrder::BY_ID;
            mgr.listAll(order);
            break;
        }

        case 6:
            std::cout << "\n  Goodbye!\n\n";
            return 0;

        default:
            std::cout << "  [!] Invalid choice. Enter 1-6.\n";
        }
    }
}
