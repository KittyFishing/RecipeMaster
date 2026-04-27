#include <iostream>
#include <functional>
#include <cstring>
#include "../src/data/RecipeRepository.h"
#include "../src/data/DataLoader.h"
#include "../src/entity/Recipe.h"
#include "../src/entity/Ingredient.h"

// 外部声明的测试框架函数和变量
extern void registerTest(const std::string& name, std::function<void()> func);
extern int testCount;
extern int passCount;
extern int failCount;

#define TEST_ASSERT(condition) \
    do { \
        testCount++; \
        if (!(condition)) { \
            std::cout << "  [FAIL] Assertion failed: " << #condition << " at line " << __LINE__ << std::endl; \
            failCount++; \
        } else { \
            passCount++; \
        } \
    } while(0)

// 辅助函数：获取干净的仓库实例
RecipeRepository* getCleanRepository() {
    RecipeRepository* repo = RecipeRepository::getInstance();
    repo->clearAllData();
    return repo;
}

// 测试单例模式
void testSingleton() {
    RecipeRepository* repo1 = RecipeRepository::getInstance();
    RecipeRepository* repo2 = RecipeRepository::getInstance();
    TEST_ASSERT(repo1 == repo2);
}

// 测试添加菜谱
void testAddRecipe() {
    RecipeRepository* repo = getCleanRepository();
    
    TEST_ASSERT(repo->getRecipeCount() == 0);
    
    Recipe recipe(1, "测试菜", CuisineType::HOME_STYLE, DifficultyLevel::EASY, 30);
    repo->addRecipe(recipe);
    
    TEST_ASSERT(repo->getRecipeCount() == 1);
}

// 测试根据ID获取菜谱
void testGetRecipeById() {
    RecipeRepository* repo = getCleanRepository();
    
    Recipe recipe(1, "测试菜", CuisineType::HOME_STYLE, DifficultyLevel::EASY, 30);
    repo->addRecipe(recipe);
    
    const Recipe* found = repo->getRecipeById(1);
    TEST_ASSERT(found != nullptr);
    TEST_ASSERT(found->getName() == "测试菜");
    
    const Recipe* notFound = repo->getRecipeById(999);
    TEST_ASSERT(notFound == nullptr);
}

// 测试根据名称获取菜谱
void testGetRecipeByName() {
    RecipeRepository* repo = getCleanRepository();
    
    Recipe recipe(1, "番茄炒蛋", CuisineType::HOME_STYLE, DifficultyLevel::EASY, 30);
    repo->addRecipe(recipe);
    
    const Recipe* found = repo->getRecipeByName("番茄炒蛋");
    TEST_ASSERT(found != nullptr);
    TEST_ASSERT(found->getId() == 1);
    
    const Recipe* notFound = repo->getRecipeByName("不存在的菜");
    TEST_ASSERT(notFound == nullptr);
}

// 测试获取所有菜谱
void testGetAllRecipes() {
    RecipeRepository* repo = getCleanRepository();
    
    Recipe recipe1(1, "菜1", CuisineType::HOME_STYLE, DifficultyLevel::EASY, 30);
    Recipe recipe2(2, "菜2", CuisineType::SICHUAN, DifficultyLevel::MEDIUM, 45);
    repo->addRecipe(recipe1);
    repo->addRecipe(recipe2);
    
    std::vector<const Recipe*> all = repo->getAllRecipes();
    TEST_ASSERT(all.size() == 2);
}

// 测试根据菜系获取菜谱
void testGetRecipesByCuisine_repo() {
    RecipeRepository* repo = getCleanRepository();
    
    Recipe recipe1(1, "川菜1", CuisineType::SICHUAN, DifficultyLevel::EASY, 30);
    Recipe recipe2(2, "川菜2", CuisineType::SICHUAN, DifficultyLevel::MEDIUM, 45);
    Recipe recipe3(3, "粤菜1", CuisineType::CANTONESE, DifficultyLevel::EASY, 30);
    repo->addRecipe(recipe1);
    repo->addRecipe(recipe2);
    repo->addRecipe(recipe3);
    
    std::vector<const Recipe*> sichuanRecipes = repo->getRecipesByCuisine(CuisineType::SICHUAN);
    TEST_ASSERT(sichuanRecipes.size() == 2);
    
    std::vector<const Recipe*> cantoneseRecipes = repo->getRecipesByCuisine(CuisineType::CANTONESE);
    TEST_ASSERT(cantoneseRecipes.size() == 1);
}

// 测试收藏功能
void testFavorites() {
    RecipeRepository* repo = getCleanRepository();
    
    Recipe recipe1(1, "菜1", CuisineType::HOME_STYLE, DifficultyLevel::EASY, 30);
    Recipe recipe2(2, "菜2", CuisineType::SICHUAN, DifficultyLevel::MEDIUM, 45);
    repo->addRecipe(recipe1);
    repo->addRecipe(recipe2);
    
    // 测试初始状态
    TEST_ASSERT(repo->isFavorite(1) == false);
    TEST_ASSERT(repo->isFavorite(2) == false);
    
    // 测试添加收藏
    repo->addToFavorites(1);
    TEST_ASSERT(repo->isFavorite(1) == true);
    TEST_ASSERT(repo->isFavorite(2) == false);
    
    // 测试获取收藏列表
    std::vector<const Recipe*> favorites = repo->getFavorites();
    TEST_ASSERT(favorites.size() == 1);
    TEST_ASSERT(favorites[0]->getId() == 1);
    
    // 测试添加第二个收藏
    repo->addToFavorites(2);
    favorites = repo->getFavorites();
    TEST_ASSERT(favorites.size() == 2);
    
    // 测试移除收藏
    repo->removeFromFavorites(1);
    TEST_ASSERT(repo->isFavorite(1) == false);
    TEST_ASSERT(repo->isFavorite(2) == true);
    
    favorites = repo->getFavorites();
    TEST_ASSERT(favorites.size() == 1);
    TEST_ASSERT(favorites[0]->getId() == 2);
}

// 测试清空收藏
void testClearFavorites() {
    RecipeRepository* repo = getCleanRepository();
    
    Recipe recipe(1, "测试菜", CuisineType::HOME_STYLE, DifficultyLevel::EASY, 30);
    repo->addRecipe(recipe);
    
    repo->addToFavorites(1);
    TEST_ASSERT(repo->isFavorite(1) == true);
    
    repo->clearFavorites();
    TEST_ASSERT(repo->isFavorite(1) == false);
    TEST_ASSERT(repo->getFavorites().size() == 0);
}

// 测试加载初始数据
void testLoadInitialData() {
    RecipeRepository* repo = getCleanRepository();
    
    DataLoader::loadInitialData(repo);
    
    // 验证加载了10道菜谱
    TEST_ASSERT(repo->getRecipeCount() == 10);
    
    // 验证可以获取到特定菜谱
    const Recipe* tomatoEgg = repo->getRecipeByName("番茄炒蛋");
    TEST_ASSERT(tomatoEgg != nullptr);
    TEST_ASSERT(tomatoEgg->getCuisine() == CuisineType::HOME_STYLE);
    
    const Recipe* kungPaoChicken = repo->getRecipeByName("宫保鸡丁");
    TEST_ASSERT(kungPaoChicken != nullptr);
    TEST_ASSERT(kungPaoChicken->getCuisine() == CuisineType::SICHUAN);
}

// 注册Repository测试
void registerRepositoryTests() {
    registerTest("Repository: 单例模式", testSingleton);
    registerTest("Repository: 添加菜谱", testAddRecipe);
    registerTest("Repository: 根据ID获取", testGetRecipeById);
    registerTest("Repository: 根据名称获取", testGetRecipeByName);
    registerTest("Repository: 获取所有菜谱", testGetAllRecipes);
    registerTest("Repository: 根据菜系获取", testGetRecipesByCuisine_repo);
    registerTest("Repository: 收藏功能", testFavorites);
    registerTest("Repository: 清空收藏", testClearFavorites);
    registerTest("Repository: 加载初始数据", testLoadInitialData);
}
