#include "RecipeService.h"
#include <cstdlib>
#include <ctime>

// 构造函数
RecipeService::RecipeService() {
    repository = RecipeRepository::getInstance();
}

// 根据ID获取菜谱
const Recipe* RecipeService::getRecipe(int id) const {
    return repository->getRecipeById(id);
}

// 获取所有菜谱
std::vector<const Recipe*> RecipeService::getAllRecipes() const {
    return repository->getAllRecipes();
}

// 根据菜系获取菜谱
std::vector<const Recipe*> RecipeService::getRecipesByCuisine(CuisineType cuisine) const {
    return repository->getRecipesByCuisine(cuisine);
}

// 随机获取一道菜谱
const Recipe* RecipeService::getRandomRecipe() const {
    std::vector<const Recipe*> allRecipes = repository->getAllRecipes();
    if (allRecipes.empty()) {
        return nullptr;
    }
    
    // 使用当前时间作为随机种子
    static bool seeded = false;
    if (!seeded) {
        std::srand(static_cast<unsigned int>(std::time(nullptr)));
        seeded = true;
    }
    
    int randomIndex = std::rand() % allRecipes.size();
    return allRecipes[randomIndex];
}

// 获取菜谱总数
size_t RecipeService::getRecipeCount() const {
    return repository->getRecipeCount();
}
