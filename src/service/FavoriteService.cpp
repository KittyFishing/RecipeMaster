#include "FavoriteService.h"

// 构造函数
FavoriteService::FavoriteService() {
    repository = RecipeRepository::getInstance();
}

// 添加到收藏
void FavoriteService::addFavorite(int recipeId) {
    repository->addToFavorites(recipeId);
}

// 从收藏中移除
void FavoriteService::removeFavorite(int recipeId) {
    repository->removeFromFavorites(recipeId);
}

// 检查是否已收藏
bool FavoriteService::isFavorite(int recipeId) const {
    return repository->isFavorite(recipeId);
}

// 获取所有收藏的菜谱
std::vector<const Recipe*> FavoriteService::getAllFavorites() const {
    return repository->getFavorites();
}

// 切换收藏状态
void FavoriteService::toggleFavorite(int recipeId) {
    if (isFavorite(recipeId)) {
        removeFavorite(recipeId);
    } else {
        addFavorite(recipeId);
    }
}

// 清空所有收藏
void FavoriteService::clearAllFavorites() {
    repository->clearFavorites();
}

// 获取收藏数量
size_t FavoriteService::getFavoriteCount() const {
    return repository->getFavorites().size();
}
