#pragma once
#include "../model/Item.h"
#include <vector>
#include <string>
#include <optional>

class JsonRepository {
public:
    explicit JsonRepository(const std::string& filePath);

    std::vector<Item>   findAll()              const;
    std::optional<Item> findById(int id)       const;
    bool                create(const Item& item);
    bool                update(const Item& item);
    bool                remove(int id);

private:
    std::vector<Item> load()                          const;
    void              save(const std::vector<Item>&)  const;

    std::string m_filePath;
};
