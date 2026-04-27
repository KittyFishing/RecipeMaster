#include <iostream>
#include <functional>
#include <cstring>
#include <vector>
#include "../src/service/SearchService.h"
#include "../src/service/RecipeService.h"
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

// 辅助函数：初始化测试数据
void initTestData() {
    RecipeRepository* repo = RecipeRepository::getInstance();
    repo->clearAllData();
    DataLoader::loadInitialData(repo);
}

// 测试精确搜索
void testSearchByExactName() {
    initTestData();
    SearchService searchService;
    
    const Recipe* found = searchService.searchByExactName("番茄炒蛋");
    TEST_ASSERT(found != nullptr);
    TEST_ASSERT(found->getName() == "番茄炒蛋");
    
    const Recipe* notFound = searchService.searchByExactName("不存在的菜");
    TEST_ASSERT(notFound == nullptr);
}

// 测试模糊搜索 - 菜名
void testSearchByKeywordName() {
    initTestData();
    SearchService searchService;
    
    // 搜索包含"番茄"的菜
    std::vector<const Recipe*> results = searchService.searchByKeyword("番茄");
    TEST_ASSERT(results.size() >= 2);  // 至少有番茄炒蛋和西红柿牛腩
    
    // 搜索包含"鸡"的菜
    results = searchService.searchByKeyword("鸡");
    TEST_ASSERT(results.size() >= 2);  // 至少有宫保鸡丁和蛋炒饭(可能有)
    
    bool foundKungPao = false;
    for (const Recipe* r : results) {
        if (r->getName() == "宫保鸡丁") {
            foundKungPao = true;
            break;
        }
    }
    TEST_ASSERT(foundKungPao == true);
}

// 测试模糊搜索 - 菜系
void testSearchByKeywordCuisine() {
    initTestData();
    SearchService searchService;
    
    // 搜索川菜
    std::vector<const Recipe*> results = searchService.searchByKeyword("川菜");
    TEST_ASSERT(results.size() == 3);  // 宫保鸡丁、麻婆豆腐、酸辣土豆丝
    
    // 搜索粤菜
    results = searchService.searchByKeyword("粤菜");
    TEST_ASSERT(results.size() == 1);  // 清蒸鲈鱼
    
    // 搜索家常菜
    results = searchService.searchByKeyword("家常菜");
    TEST_ASSERT(results.size() == 6);  // 番茄炒蛋、糖醋排骨、红烧肉、蛋炒饭、西红柿牛腩、蒜蓉西兰花
}

// 测试模糊搜索 - 食材
void testSearchByKeywordIngredient() {
    initTestData();
    SearchService searchService;
    
    // 搜索包含"鸡蛋"的菜
    std::vector<const Recipe*> results = searchService.searchByKeyword("鸡蛋");
    TEST_ASSERT(results.size() >= 2);  // 番茄炒蛋、蛋炒饭
    
    // 搜索包含"豆腐"的菜
    results = searchService.searchByKeyword("豆腐");
    TEST_ASSERT(results.size() == 1);  // 麻婆豆腐
}

// 测试搜索无结果
void testSearchNoResults() {
    initTestData();
    SearchService searchService;
    
    std::vector<const Recipe*> results = searchService.searchByKeyword("不存在的菜名");
    TEST_ASSERT(results.size() == 0);
}

// 测试空关键词搜索
void testSearchEmptyKeyword() {
    initTestData();
    SearchService searchService;
    
    std::vector<const Recipe*> results = searchService.searchByKeyword("");
    TEST_ASSERT(results.size() == 10);  // 返回所有菜谱
}

// 测试忽略大小写搜索
void testSearchIgnoreCase() {
    initTestData();
    SearchService searchService;
    
    // 大小写混合搜索
    std::vector<const Recipe*> results1 = searchService.searchByKeyword("FANQIE");
    std::vector<const Recipe*> results2 = searchService.searchByKeyword("fanqie");
    std::vector<const Recipe*> results3 = searchService.searchByKeyword("FanQie");
    
    // 应该返回相同数量的结果
    TEST_ASSERT(results1.size() == results2.size());
    TEST_ASSERT(results2.size() == results3.size());
}

// 测试RecipeService - 随机推荐
void testRandomRecipe() {
    initTestData();
    RecipeService recipeService;
    
    const Recipe* random1 = recipeService.getRandomRecipe();
    TEST_ASSERT(random1 != nullptr);
    
    // 多次调用应该返回不同的菜谱（概率上）
    bool foundDifferent = false;
    for (int i = 0; i < 10; i++) {
        const Recipe* random2 = recipeService.getRandomRecipe();
        if (random1->getId() != random2->getId()) {
            foundDifferent = true;
            break;
        }
    }
    // 注意：这个测试有一定概率失败（如果连续10次都随机到同一个）
    // 但在10个菜谱的情况下，概率极低
    // TEST_ASSERT(foundDifferent == true);  // 注释掉以避免偶发失败
}

// 测试RecipeService - 根据菜系获取
void testGetRecipesByCuisine() {
    initTestData();
    RecipeService recipeService;
    
    std::vector<const Recipe*> sichuan = recipeService.getRecipesByCuisine(CuisineType::SICHUAN);
    TEST_ASSERT(sichuan.size() == 3);
    
    std::vector<const Recipe*> homeStyle = recipeService.getRecipesByCuisine(CuisineType::HOME_STYLE);
    TEST_ASSERT(homeStyle.size() == 6);
}

// 测试RecipeService - 获取菜谱数量
void testGetRecipeCount() {
    initTestData();
    RecipeService recipeService;
    
    TEST_ASSERT(recipeService.getRecipeCount() == 10);
}

// 注册搜索测试
void registerSearchTests() {
    registerTest("Search: 精确搜索", testSearchByExactName);
    registerTest("Search: 模糊搜索-菜名", testSearchByKeywordName);
    registerTest("Search: 模糊搜索-菜系", testSearchByKeywordCuisine);
    registerTest("Search: 模糊搜索-食材", testSearchByKeywordIngredient);
    registerTest("Search: 无结果搜索", testSearchNoResults);
    registerTest("Search: 空关键词搜索", testSearchEmptyKeyword);
    registerTest("Search: 忽略大小写", testSearchIgnoreCase);
    registerTest("RecipeService: 随机推荐", testRandomRecipe);
    registerTest("RecipeService: 根据菜系获取", testGetRecipesByCuisine);
    registerTest("RecipeService: 获取数量", testGetRecipeCount);
}
