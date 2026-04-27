#include "SearchService.h"
#include "../utils/StringUtils.h"

// 构造函数
SearchService::SearchService() {
    repository = RecipeRepository::getInstance();
}

// 精确搜索
const Recipe* SearchService::searchByExactName(const std::string& name) const {
    return repository->getRecipeByName(name);
}

// 模糊搜索
std::vector<const Recipe*> SearchService::searchByKeyword(const std::string& keyword) const {
    std::vector<const Recipe*> results;
    std::vector<const Recipe*> allRecipes = repository->getAllRecipes();
    
    std::string trimmedKeyword = StringUtils::trim(keyword);
    if (trimmedKeyword.empty()) {
        return allRecipes;
    }
    
    for (const Recipe* recipe : allRecipes) {
        // 搜索菜名
        if (StringUtils::containsIgnoreCase(recipe->getName(), trimmedKeyword)) {
            results.push_back(recipe);
            continue;
        }
        
        // 搜索菜系
        if (StringUtils::containsIgnoreCase(recipe->getCuisineString(), trimmedKeyword)) {
            results.push_back(recipe);
            continue;
        }
        
        // 搜索食材
        for (const auto& ingredient : recipe->getIngredients()) {
            if (StringUtils::containsIgnoreCase(ingredient.name, trimmedKeyword)) {
                results.push_back(recipe);
                break;
            }
        }
    }
    
    return results;
}

// 多条件搜索
std::vector<const Recipe*> SearchService::search(const std::string& keyword, 
                                                  CuisineType cuisine,
                                                  DifficultyLevel difficulty) const {
    std::vector<const Recipe*> results;
    std::vector<const Recipe*> allRecipes = repository->getAllRecipes();
    
    std::string trimmedKeyword = StringUtils::trim(keyword);
    
    for (const Recipe* recipe : allRecipes) {
        // 检查菜系条件
        if (cuisine != CuisineType::UNKNOWN && recipe->getCuisine() != cuisine) {
            continue;
        }
        
        // 检查难度条件
        if (difficulty != DifficultyLevel::EASY && 
            recipe->getDifficulty() != difficulty) {
            // 注意：这里需要处理难度等级的比较
        }
        
        // 检查关键词条件
        if (!trimmedKeyword.empty()) {
            bool matchKeyword = false;
            
            // 搜索菜名
            if (StringUtils::containsIgnoreCase(recipe->getName(), trimmedKeyword)) {
                matchKeyword = true;
            }
            // 搜索菜系
            else if (StringUtils::containsIgnoreCase(recipe->getCuisineString(), trimmedKeyword)) {
                matchKeyword = true;
            }
            // 搜索食材
            else {
                for (const auto& ingredient : recipe->getIngredients()) {
                    if (StringUtils::containsIgnoreCase(ingredient.name, trimmedKeyword)) {
                        matchKeyword = true;
                        break;
                    }
                }
            }
            
            if (!matchKeyword) {
                continue;
            }
        }
        
        results.push_back(recipe);
    }
    
    return results;
}
