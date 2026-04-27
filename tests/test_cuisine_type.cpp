#include <iostream>
#include <functional>
#include <cstring>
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

// 测试菜系转字符串
void testCuisineToString() {
    TEST_ASSERT(CuisineTypeUtils::toString(CuisineType::SICHUAN) == "SICHUAN");
    TEST_ASSERT(CuisineTypeUtils::toString(CuisineType::CANTONESE) == "CANTONESE");
    TEST_ASSERT(CuisineTypeUtils::toString(CuisineType::HOME_STYLE) == "HOME_STYLE");
    TEST_ASSERT(CuisineTypeUtils::toString(CuisineType::UNKNOWN) == "UNKNOWN");
}

// 测试菜系转中文
void testCuisineToChinese() {
    TEST_ASSERT(CuisineTypeUtils::toChineseString(CuisineType::SICHUAN) == "川菜");
    TEST_ASSERT(CuisineTypeUtils::toChineseString(CuisineType::CANTONESE) == "粤菜");
    TEST_ASSERT(CuisineTypeUtils::toChineseString(CuisineType::SHANDONG) == "鲁菜");
    TEST_ASSERT(CuisineTypeUtils::toChineseString(CuisineType::HOME_STYLE) == "家常菜");
    TEST_ASSERT(CuisineTypeUtils::toChineseString(CuisineType::UNKNOWN) == "未知");
}

// 测试字符串转菜系
void testStringToCuisine() {
    TEST_ASSERT(CuisineTypeUtils::fromString("川菜") == CuisineType::SICHUAN);
    TEST_ASSERT(CuisineTypeUtils::fromString("粤菜") == CuisineType::CANTONESE);
    TEST_ASSERT(CuisineTypeUtils::fromString("家常菜") == CuisineType::HOME_STYLE);
    TEST_ASSERT(CuisineTypeUtils::fromString("SICHUAN") == CuisineType::SICHUAN);
    TEST_ASSERT(CuisineTypeUtils::fromString("不存在的菜系") == CuisineType::UNKNOWN);
}

// 测试难度转字符串
void testDifficultyToString() {
    TEST_ASSERT(CuisineTypeUtils::difficultyToString(DifficultyLevel::EASY) == "EASY");
    TEST_ASSERT(CuisineTypeUtils::difficultyToString(DifficultyLevel::MEDIUM) == "MEDIUM");
    TEST_ASSERT(CuisineTypeUtils::difficultyToString(DifficultyLevel::HARD) == "HARD");
}

// 测试难度转中文
void testDifficultyToChinese() {
    TEST_ASSERT(CuisineTypeUtils::difficultyToChineseString(DifficultyLevel::EASY) == "简单");
    TEST_ASSERT(CuisineTypeUtils::difficultyToChineseString(DifficultyLevel::MEDIUM) == "中等");
    TEST_ASSERT(CuisineTypeUtils::difficultyToChineseString(DifficultyLevel::HARD) == "困难");
}

// 测试难度转星级
void testDifficultyToStars() {
    TEST_ASSERT(CuisineTypeUtils::difficultyToStars(DifficultyLevel::EASY) == "⭐");
    TEST_ASSERT(CuisineTypeUtils::difficultyToStars(DifficultyLevel::MEDIUM) == "⭐⭐");
    TEST_ASSERT(CuisineTypeUtils::difficultyToStars(DifficultyLevel::HARD) == "⭐⭐⭐");
}

// 注册CuisineType测试
void registerCuisineTypeTests() {
    registerTest("CuisineType: 转字符串", testCuisineToString);
    registerTest("CuisineType: 转中文", testCuisineToChinese);
    registerTest("CuisineType: 字符串转枚举", testStringToCuisine);
    registerTest("CuisineType: 难度转字符串", testDifficultyToString);
    registerTest("CuisineType: 难度转中文", testDifficultyToChinese);
    registerTest("CuisineType: 难度转星级", testDifficultyToStars);
}
