#include <iostream>
#include <functional>
#include <cstring>
#include "../src/entity/Recipe.h"
#include "../src/entity/Ingredient.h"
#include "../src/entity/CuisineType.h"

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

// 测试Recipe类构造函数
void testRecipeConstructor() {
    Recipe recipe(1, "测试菜谱", CuisineType::HOME_STYLE, DifficultyLevel::EASY, 30);
    
    TEST_ASSERT(recipe.getId() == 1);
    TEST_ASSERT(recipe.getName() == "测试菜谱");
    TEST_ASSERT(recipe.getCuisine() == CuisineType::HOME_STYLE);
    TEST_ASSERT(recipe.getDifficulty() == DifficultyLevel::EASY);
    TEST_ASSERT(recipe.getTimeMinutes() == 30);
}

// 测试添加食材
void testAddIngredient() {
    Recipe recipe(1, "测试菜谱", CuisineType::HOME_STYLE, DifficultyLevel::EASY, 30);
    
    TEST_ASSERT(recipe.getIngredients().size() == 0);
    
    recipe.addIngredient(Ingredient("鸡蛋", "2个"));
    TEST_ASSERT(recipe.getIngredients().size() == 1);
    
    recipe.addIngredient(Ingredient("番茄", "1个"));
    TEST_ASSERT(recipe.getIngredients().size() == 2);
    
    // 检查食材内容
    TEST_ASSERT(recipe.getIngredients()[0].name == "鸡蛋");
    TEST_ASSERT(recipe.getIngredients()[0].amount == "2个");
}

// 测试添加步骤
void testAddStep() {
    Recipe recipe(1, "测试菜谱", CuisineType::HOME_STYLE, DifficultyLevel::EASY, 30);
    
    TEST_ASSERT(recipe.getSteps().size() == 0);
    
    recipe.addStep("步骤一");
    TEST_ASSERT(recipe.getSteps().size() == 1);
    
    recipe.addStep("步骤二");
    TEST_ASSERT(recipe.getSteps().size() == 2);
    
    // 检查步骤内容
    TEST_ASSERT(recipe.getSteps()[0] == "步骤一");
    TEST_ASSERT(recipe.getSteps()[1] == "步骤二");
}

// 测试设置和获取小贴士
void testTips() {
    Recipe recipe(1, "测试菜谱", CuisineType::HOME_STYLE, DifficultyLevel::EASY, 30);
    
    TEST_ASSERT(recipe.getTips() == "");
    
    recipe.setTips("这是一个小贴士");
    TEST_ASSERT(recipe.getTips() == "这是一个小贴士");
}

// 测试难度字符串转换
void testDifficultyString() {
    Recipe recipe1(1, "简单菜", CuisineType::HOME_STYLE, DifficultyLevel::EASY, 30);
    Recipe recipe2(2, "中等菜", CuisineType::HOME_STYLE, DifficultyLevel::MEDIUM, 30);
    Recipe recipe3(3, "困难菜", CuisineType::HOME_STYLE, DifficultyLevel::HARD, 30);
    
    TEST_ASSERT(recipe1.getDifficultyString() == "简单");
    TEST_ASSERT(recipe2.getDifficultyString() == "中等");
    TEST_ASSERT(recipe3.getDifficultyString() == "困难");
}

// 测试菜系字符串转换
void testCuisineString() {
    Recipe recipe1(1, "川菜", CuisineType::SICHUAN, DifficultyLevel::EASY, 30);
    Recipe recipe2(2, "粤菜", CuisineType::CANTONESE, DifficultyLevel::EASY, 30);
    Recipe recipe3(3, "家常菜", CuisineType::HOME_STYLE, DifficultyLevel::EASY, 30);
    
    TEST_ASSERT(recipe1.getCuisineString() == "川菜");
    TEST_ASSERT(recipe2.getCuisineString() == "粤菜");
    TEST_ASSERT(recipe3.getCuisineString() == "家常菜");
}

// 测试难度星级转换
void testDifficultyStars() {
    Recipe recipe1(1, "简单菜", CuisineType::HOME_STYLE, DifficultyLevel::EASY, 30);
    Recipe recipe2(2, "中等菜", CuisineType::HOME_STYLE, DifficultyLevel::MEDIUM, 30);
    Recipe recipe3(3, "困难菜", CuisineType::HOME_STYLE, DifficultyLevel::HARD, 30);
    
    TEST_ASSERT(recipe1.getDifficultyStars() == "⭐");
    TEST_ASSERT(recipe2.getDifficultyStars() == "⭐⭐");
    TEST_ASSERT(recipe3.getDifficultyStars() == "⭐⭐⭐");
}

// 注册Recipe测试
void registerRecipeTests() {
    registerTest("Recipe: 构造函数", testRecipeConstructor);
    registerTest("Recipe: 添加食材", testAddIngredient);
    registerTest("Recipe: 添加步骤", testAddStep);
    registerTest("Recipe: 小贴士", testTips);
    registerTest("Recipe: 难度字符串", testDifficultyString);
    registerTest("Recipe: 菜系字符串", testCuisineString);
    registerTest("Recipe: 难度星级", testDifficultyStars);
}
