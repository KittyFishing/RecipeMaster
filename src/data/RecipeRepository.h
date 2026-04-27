#ifndef RECIPE_REPOSITORY_H
#define RECIPE_REPOSITORY_H

#include <vector>
#include <unordered_set>
#include <memory>
#include "../entity/Recipe.h"

class RecipeRepository {
private:
    static RecipeRepository* instance;
    std::vector<Recipe> recipes;
    std::unordered_set<int> favorites;
    
    // 私有构造函数（单例模式）
    RecipeRepository();
    
    // 禁止拷贝
    RecipeRepository(const RecipeRepository&) = delete;
    RecipeRepository& operator=(const RecipeRepository&) = delete;
    
public:
    // 获取单例实例
    static RecipeRepository* getInstance();
    
    // 菜谱管理
    void addRecipe(const Recipe& recipe);
    const Recipe* getRecipeById(int id) const;
    const Recipe* getRecipeByName(const std::string& name) const;
    std::vector<const Recipe*> getAllRecipes() const;
    std::vector<const Recipe*> getRecipesByCuisine(CuisineType cuisine) const;
    
    // 获取菜谱数量
    size_t getRecipeCount() const { return recipes.size(); }
    
    // 收藏管理
    void addToFavorites(int recipeId);
    void removeFromFavorites(int recipeId);
    bool isFavorite(int recipeId) const;
    std::vector<const Recipe*> getFavorites() const;
    void clearFavorites();
    
    // 数据初始化
    void initializeData();
    void clearAllData();
};

#endif // RECIPE_REPOSITORY_H
