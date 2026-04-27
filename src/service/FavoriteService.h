#ifndef FAVORITE_SERVICE_H
#define FAVORITE_SERVICE_H

#include <vector>
#include "../entity/Recipe.h"
#include "../data/RecipeRepository.h"

class FavoriteService {
private:
    RecipeRepository* repository;
    
public:
    FavoriteService();
    
    void addFavorite(int recipeId);
    void removeFavorite(int recipeId);
    bool isFavorite(int recipeId) const;
    std::vector<const Recipe*> getAllFavorites() const;
    void toggleFavorite(int recipeId);
    void clearAllFavorites();
    size_t getFavoriteCount() const;
};

#endif // FAVORITE_SERVICE_H
