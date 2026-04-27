#ifndef INGREDIENT_H
#define INGREDIENT_H

#include <string>

// 食材结构体
struct Ingredient {
    std::string name;    // 食材名
    std::string amount;  // 用量
    
    Ingredient(const std::string& name, const std::string& amount)
        : name(name), amount(amount) {}
    
    // 默认构造函数
    Ingredient() = default;
};

#endif // INGREDIENT_H
