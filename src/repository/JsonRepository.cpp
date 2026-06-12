#include "JsonRepository.h"
#include <fstream>
#include <algorithm>
#include <filesystem>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

JsonRepository::JsonRepository(const std::string& filePath)
    : m_filePath(filePath) {}

std::vector<Item> JsonRepository::load() const {
    std::ifstream file(m_filePath);
    if (!file.is_open()) return {};
    try {
        json j;
        file >> j;
        return j.at("items").get<std::vector<Item>>();
    } catch (...) {
        return {};
    }
}

void JsonRepository::save(const std::vector<Item>& items) const {
    std::filesystem::create_directories(
        std::filesystem::path(m_filePath).parent_path());
    json j;
    j["items"] = items;
    std::ofstream file(m_filePath);
    file << j.dump(2) << "\n";
}

std::vector<Item> JsonRepository::findAll() const {
    return load();
}

std::optional<Item> JsonRepository::findById(int id) const {
    auto items = load();
    auto it = std::find_if(items.begin(), items.end(),
        [id](const Item& i) { return i.id == id; });
    if (it == items.end()) return std::nullopt;
    return *it;
}

bool JsonRepository::create(const Item& item) {
    auto items = load();
    bool dup = std::any_of(items.begin(), items.end(),
        [&item](const Item& i) { return i.id == item.id; });
    if (dup) return false;
    items.push_back(item);
    save(items);
    return true;
}

bool JsonRepository::update(const Item& item) {
    auto items = load();
    auto it = std::find_if(items.begin(), items.end(),
        [&item](const Item& i) { return i.id == item.id; });
    if (it == items.end()) return false;
    *it = item;
    save(items);
    return true;
}

bool JsonRepository::remove(int id) {
    auto items = load();
    auto it = std::find_if(items.begin(), items.end(),
        [id](const Item& i) { return i.id == id; });
    if (it == items.end()) return false;
    items.erase(it);
    save(items);
    return true;
}
