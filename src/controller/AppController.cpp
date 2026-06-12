#include "AppController.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <limits>

AppController::AppController(JsonRepository& repo) : m_repo(repo) {}

void AppController::run() {
    bool running = true;
    while (running) {
        showMenu();
        int choice = 0;
        std::cout << "Select > ";
        std::cin >> choice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        switch (choice) {
            case 1: handleList();   break;
            case 2: handleRead();   break;
            case 3: handleCreate(); break;
            case 4: handleUpdate(); break;
            case 5: handleDelete(); break;
            case 0: running = false; break;
            default: std::cout << "[ERR] Invalid option.\n"; break;
        }
    }
    std::cout << "[OK]  Goodbye.\n";
}

void AppController::showMenu() const {
    std::cout << "\n====== Data Persistence PoC ======\n"
              << " 1. List All   (Read All)\n"
              << " 2. Find by ID (Read One)\n"
              << " 3. Create\n"
              << " 4. Update\n"
              << " 5. Delete\n"
              << " 0. Exit\n"
              << "==================================\n";
}

static void printItem(const Item& item) {
    std::cout << std::fixed << std::setprecision(2)
              << "  [" << std::setw(3) << item.id << "] "
              << std::left << std::setw(16) << item.name
              << "| " << std::setw(12) << item.category
              << "| " << item.value << "\n";
}

void AppController::handleList() {
    auto items = m_repo.findAll();
    std::cout << "\n--- All Items (" << items.size() << ") ---\n";
    if (items.empty()) { std::cout << "  (empty)\n"; return; }
    for (const auto& item : items) printItem(item);
}

void AppController::handleRead() {
    std::cout << "Item ID > ";
    int id; std::cin >> id; std::cin.ignore();
    auto item = m_repo.findById(id);
    if (!item) { std::cout << "[ERR] Not found.\n"; return; }
    std::cout << "\n--- Item Detail ---\n"
              << "  ID      : " << item->id       << "\n"
              << "  Name    : " << item->name     << "\n"
              << "  Category: " << item->category << "\n"
              << "  Value   : " << std::fixed << std::setprecision(2)
              << item->value << "\n";
}

void AppController::handleCreate() {
    auto items = m_repo.findAll();
    int newId = items.empty() ? 1 :
        std::max_element(items.begin(), items.end(),
            [](const Item& a, const Item& b){ return a.id < b.id; })->id + 1;

    std::cout << "Name     > ";
    std::string name; std::getline(std::cin, name);
    std::cout << "Category > ";
    std::string category; std::getline(std::cin, category);
    std::cout << "Value    > ";
    double value; std::cin >> value; std::cin.ignore();

    if (m_repo.create({ newId, name, category, value }))
        std::cout << "[OK]  Created. (ID=" << newId << ")\n";
    else
        std::cout << "[ERR] Failed to create.\n";
}

void AppController::handleUpdate() {
    std::cout << "Item ID to update > ";
    int id; std::cin >> id; std::cin.ignore();
    auto existing = m_repo.findById(id);
    if (!existing) { std::cout << "[ERR] Not found.\n"; return; }

    std::cout << "New Name     [" << existing->name     << "] > ";
    std::string name; std::getline(std::cin, name);
    std::cout << "New Category [" << existing->category << "] > ";
    std::string category; std::getline(std::cin, category);
    std::cout << "New Value    [" << std::fixed << std::setprecision(2)
              << existing->value << "] > ";
    double value; std::cin >> value; std::cin.ignore();

    if (name.empty())     name     = existing->name;
    if (category.empty()) category = existing->category;

    if (m_repo.update({ id, name, category, value }))
        std::cout << "[OK]  Updated.\n";
    else
        std::cout << "[ERR] Failed to update.\n";
}

void AppController::handleDelete() {
    std::cout << "Item ID to delete > ";
    int id; std::cin >> id; std::cin.ignore();
    if (m_repo.remove(id))
        std::cout << "[OK]  Deleted.\n";
    else
        std::cout << "[ERR] Not found.\n";
}
