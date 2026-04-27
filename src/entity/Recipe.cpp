#include "Recipe.h"

// 构造函数
Recipe::Recipe(int id, const std::string& name, CuisineType cuisine,
               DifficultyLevel difficulty, int timeMinutes)
    : id(id), name(name), cuisine(cuisine), 
      difficulty(difficulty), timeMinutes(timeMinutes) {
}

// 添加食材
void Recipe::addIngredient(const Ingredient& ingredient) {
    ingredients.push_back(ingredient);
}

// 添加步骤
void Recipe::addStep(const std::string& step) {
    steps.push_back(step);
}

// 获取难度字符串
std::string Recipe::getDifficultyString() const {
    return CuisineTypeUtils::difficultyToChineseString(difficulty);
}

// 获取菜系字符串
std::string Recipe::getCuisineString() const {
    return CuisineTypeUtils::toChineseString(cuisine);
}

// 获取难度星级
std::string Recipe::getDifficultyStars() const {
    return CuisineTypeUtils::difficultyToStars(difficulty);
}
