#pragma once
#include <string>
#include <nlohmann/json.hpp>

struct Item {
    int         id;
    std::string name;
    std::string category;
    double      value;
};

// nlohmann 자동 직렬화/역직렬화 등록
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Item, id, name, category, value)
