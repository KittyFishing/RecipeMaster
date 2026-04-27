#include <iostream>
#include <string>
#include <vector>
#include <functional>

// 简单的测试框架
int testCount = 0;
int passCount = 0;
int failCount = 0;
std::string currentTestName;

// 测试用例结构
struct TestCase {
    std::string name;
    std::function<void()> testFunc;
};

static std::vector<TestCase> testCases;

// 注册测试用例
void registerTest(const std::string& name, std::function<void()> func) {
    testCases.push_back({name, func});
}

// 断言宏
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

#define TEST_ASSERT_EQUALS(expected, actual) \
    do { \
        testCount++; \
        if ((expected) != (actual)) { \
            std::cout << "  [FAIL] Expected: " << (expected) << ", Actual: " << (actual) << " at line " << __LINE__ << std::endl; \
            failCount++; \
        } else { \
            passCount++; \
        } \
    } while(0)

#define TEST_ASSERT_NOT_NULL(ptr) \
    do { \
        testCount++; \
        if ((ptr) == nullptr) { \
            std::cout << "  [FAIL] Expected non-null pointer at line " << __LINE__ << std::endl; \
            failCount++; \
        } else { \
            passCount++; \
        } \
    } while(0)

#define TEST_ASSERT_NULL(ptr) \
    do { \
        testCount++; \
        if ((ptr) != nullptr) { \
            std::cout << "  [FAIL] Expected null pointer at line " << __LINE__ << std::endl; \
            failCount++; \
        } else { \
            passCount++; \
        } \
    } while(0)

#define TEST_ASSERT_TRUE(condition) TEST_ASSERT(condition)
#define TEST_ASSERT_FALSE(condition) TEST_ASSERT(!(condition))

// 测试套件声明
extern void registerRecipeTests();
extern void registerSearchTests();
extern void registerRepositoryTests();
extern void registerStringUtilsTests();
extern void registerCuisineTypeTests();

// 主函数
int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "    RecipeMaster 测试套件" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << std::endl;

    // 注册所有测试
    registerCuisineTypeTests();
    registerStringUtilsTests();
    registerRepositoryTests();
    registerRecipeTests();
    registerSearchTests();

    // 执行测试
    std::cout << "共发现 " << testCases.size() << " 个测试用例" << std::endl;
    std::cout << std::endl;

    for (const auto& testCase : testCases) {
        std::cout << "运行: " << testCase.name << std::endl;
        currentTestName = testCase.name;
        
        int beforeCount = testCount;
        int beforePass = passCount;
        int beforeFail = failCount;
        
        try {
            testCase.testFunc();
        } catch (const std::exception& e) {
            std::cout << "  [ERROR] 异常: " << e.what() << std::endl;
            failCount++;
        } catch (...) {
            std::cout << "  [ERROR] 未知异常" << std::endl;
            failCount++;
        }
        
        int caseTests = testCount - beforeCount;
        int casePass = passCount - beforePass;
        int caseFail = failCount - beforeFail;
        
        if (caseFail == 0) {
            std::cout << "  [PASS] (" << casePass << "/" << caseTests << ")" << std::endl;
        } else {
            std::cout << "  [FAIL] (" << casePass << " passed, " << caseFail << " failed)" << std::endl;
        }
        std::cout << std::endl;
    }

    // 输出汇总
    std::cout << "========================================" << std::endl;
    std::cout << "           测试结果汇总" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "测试用例数: " << testCases.size() << std::endl;
    std::cout << "断言总数:   " << testCount << std::endl;
    std::cout << "通过:       " << passCount << std::endl;
    std::cout << "失败:       " << failCount << std::endl;
    std::cout << "通过率:     " << (testCount > 0 ? (passCount * 100 / testCount) : 0) << "%" << std::endl;
    std::cout << "========================================" << std::endl;

    return failCount > 0 ? 1 : 0;
}
