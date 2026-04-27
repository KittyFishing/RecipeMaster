#include "RecipeRepository.h"
#include "DataLoader.h"
#include "../utils/StringUtils.h"

// 初始化静态成员
RecipeRepository* RecipeRepository::instance = nullptr;

// 私有构造函数
RecipeRepository::RecipeRepository() {
}

// 获取单例实例
RecipeRepository* RecipeRepository::getInstance() {
    if (instance == nullptr) {
        instance = new RecipeRepository();
    }
    return instance;
}

// 添加菜谱
void RecipeRepository::addRecipe(const Recipe& recipe) {
    recipes.push_back(recipe);
}

// 根据ID获取菜谱
const Recipe* RecipeRepository::getRecipeById(int id) const {
    for (const auto& recipe : recipes) {
        if (recipe.getId() == id) {
            return &recipe;
        }
    }
    return nullptr;
}

// 根据名称获取菜谱（精确匹配）
const Recipe* RecipeRepository::getRecipeByName(const std::string& name) const {
    std::string lowerName = StringUtils::toLower(name);
    for (const auto& recipe : recipes) {
        if (StringUtils::toLower(recipe.getName()) == lowerName) {
            return &recipe;
        }
    }
    return nullptr;
}

// 获取所有菜谱
std::vector<const Recipe*> RecipeRepository::getAllRecipes() const {
    std::vector<const Recipe*> result;
    for (const auto& recipe : recipes) {
        result.push_back(&recipe);
    }
    return result;
}

// 根据菜系获取菜谱
std::vector<const Recipe*> RecipeRepository::getRecipesByCuisine(CuisineType cuisine) const {
    std::vector<const Recipe*> result;
    for (const auto& recipe : recipes) {
        if (recipe.getCuisine() == cuisine) {
            result.push_back(&recipe);
        }
    }
    return result;
}

// 添加到收藏
void RecipeRepository::addToFavorites(int recipeId) {
    favorites.insert(recipeId);
}

// 从收藏中移除
void RecipeRepository::removeFromFavorites(int recipeId) {
    favorites.erase(recipeId);
}

// 检查是否已收藏
bool RecipeRepository::isFavorite(int recipeId) const {
    return favorites.find(recipeId) != favorites.end();
}

// 获取所有收藏的菜谱
std::vector<const Recipe*> RecipeRepository::getFavorites() const {
    std::vector<const Recipe*> result;
    for (int id : favorites) {
        const Recipe* recipe = getRecipeById(id);
        if (recipe != nullptr) {
            result.push_back(recipe);
        }
    }
    return result;
}

// 清空收藏
void RecipeRepository::clearFavorites() {
    favorites.clear();
}

// 初始化数据
void RecipeRepository::initializeData() {
    DataLoader::loadInitialData(this);
}

// 清空所有数据
void RecipeRepository::clearAllData() {
    recipes.clear();
    favorites.clear();
}
