#ifndef SEARCH_SERVICE_H
#define SEARCH_SERVICE_H

#include <vector>
#include <string>
#include "../entity/Recipe.h"
#include "../data/RecipeRepository.h"

class SearchService {
private:
    RecipeRepository* repository;
    
public:
    SearchService();
    
    // 精确搜索
    const Recipe* searchByExactName(const std::string& name) const;
    
    // 模糊搜索
    std::vector<const Recipe*> searchByKeyword(const std::string& keyword) const;
    
    // 多条件搜索
    std::vector<const Recipe*> search(const std::string& keyword, 
                                       CuisineType cuisine,
                                       DifficultyLevel difficulty) const;
};

#endif // SEARCH_SERVICE_H
