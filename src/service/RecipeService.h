#ifndef RECIPE_SERVICE_H
#define RECIPE_SERVICE_H

#include <vector>
#include "../entity/Recipe.h"
#include "../data/RecipeRepository.h"

class RecipeService {
private:
    RecipeRepository* repository;
    
public:
    RecipeService();
    
    // 获取菜谱
    const Recipe* getRecipe(int id) const;
    std::vector<const Recipe*> getAllRecipes() const;
    std::vector<const Recipe*> getRecipesByCuisine(CuisineType cuisine) const;
    
    // 随机推荐
    const Recipe* getRandomRecipe() const;
    
    // 获取菜谱总数
    size_t getRecipeCount() const;
};

#endif // RECIPE_SERVICE_H
