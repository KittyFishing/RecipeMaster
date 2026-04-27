#include <iostream>
#include <functional>
#include <cstring>
#include <vector>
#include "../src/utils/StringUtils.h"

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

// 测试toLower函数
void testToLower() {
    TEST_ASSERT(StringUtils::toLower("HELLO") == "hello");
    TEST_ASSERT(StringUtils::toLower("hello") == "hello");
    TEST_ASSERT(StringUtils::toLower("Hello World") == "hello world");
    TEST_ASSERT(StringUtils::toLower("123ABC") == "123abc");
    TEST_ASSERT(StringUtils::toLower("") == "");
}

// 测试trim函数
void testTrim() {
    TEST_ASSERT(StringUtils::trim("  hello  ") == "hello");
    TEST_ASSERT(StringUtils::trim("hello") == "hello");
    TEST_ASSERT(StringUtils::trim("  hello world  ") == "hello world");
    TEST_ASSERT(StringUtils::trim("   ") == "");
    TEST_ASSERT(StringUtils::trim("") == "");
    TEST_ASSERT(StringUtils::trim("\t\nhello\r\n") == "hello");
}

// 测试containsIgnoreCase函数
void testContainsIgnoreCase() {
    TEST_ASSERT(StringUtils::containsIgnoreCase("Hello World", "hello") == true);
    TEST_ASSERT(StringUtils::containsIgnoreCase("Hello World", "WORLD") == true);
    TEST_ASSERT(StringUtils::containsIgnoreCase("Hello World", "lo Wo") == true);
    TEST_ASSERT(StringUtils::containsIgnoreCase("Hello World", "") == true);
    TEST_ASSERT(StringUtils::containsIgnoreCase("Hello World", "xyz") == false);
    TEST_ASSERT(StringUtils::containsIgnoreCase("", "hello") == false);
    TEST_ASSERT(StringUtils::containsIgnoreCase("", "") == true);
}

// 测试split函数
void testSplit() {
    std::vector<std::string> result1 = StringUtils::split("a,b,c", ',');
    TEST_ASSERT(result1.size() == 3);
    TEST_ASSERT(result1[0] == "a");
    TEST_ASSERT(result1[1] == "b");
    TEST_ASSERT(result1[2] == "c");
    
    std::vector<std::string> result2 = StringUtils::split("hello", ',');
    TEST_ASSERT(result2.size() == 1);
    TEST_ASSERT(result2[0] == "hello");
    
    std::vector<std::string> result3 = StringUtils::split("", ',');
    TEST_ASSERT(result3.size() == 0);
    
    std::vector<std::string> result4 = StringUtils::split("a, b, c", ',');
    TEST_ASSERT(result4.size() == 3);
    TEST_ASSERT(result4[0] == "a");
    TEST_ASSERT(result4[1] == "b");
    TEST_ASSERT(result4[2] == "c");
}

// 测试startsWithIgnoreCase函数
void testStartsWithIgnoreCase() {
    TEST_ASSERT(StringUtils::startsWithIgnoreCase("Hello World", "hello") == true);
    TEST_ASSERT(StringUtils::startsWithIgnoreCase("Hello World", "HELLO") == true);
    TEST_ASSERT(StringUtils::startsWithIgnoreCase("Hello World", "Hello") == true);
    TEST_ASSERT(StringUtils::startsWithIgnoreCase("Hello World", "world") == false);
    TEST_ASSERT(StringUtils::startsWithIgnoreCase("Hello", "Hello World") == false);
    TEST_ASSERT(StringUtils::startsWithIgnoreCase("Hello", "") == true);
}

// 注册StringUtils测试
void registerStringUtilsTests() {
    registerTest("StringUtils: toLower", testToLower);
    registerTest("StringUtils: trim", testTrim);
    registerTest("StringUtils: containsIgnoreCase", testContainsIgnoreCase);
    registerTest("StringUtils: split", testSplit);
    registerTest("StringUtils: startsWithIgnoreCase", testStartsWithIgnoreCase);
}
