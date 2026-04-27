#include "ConsoleUI.h"
#include "../utils/StringUtils.h"
#include "../entity/CuisineType.h"
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <limits>

#ifdef _WIN32
#include <windows.h>
#define CLEAR_SCREEN "cls"
#else
#define CLEAR_SCREEN "clear"
#endif

// 构造函数
ConsoleUI::ConsoleUI() {
    recipeService = new RecipeService();
    searchService = new SearchService();
    favoriteService = new FavoriteService();
    running = true;
}

// 析构函数
ConsoleUI::~ConsoleUI() {
    delete recipeService;
    delete searchService;
    delete favoriteService;
}

// 清屏
void ConsoleUI::clearScreen() {
    system(CLEAR_SCREEN);
}

// 等待用户按回车
void ConsoleUI::waitForEnter() {
    std::cout << "\n按回车键继续...";
    std::cin.get();
}

// 获取用户选择
int ConsoleUI::getUserChoice(int min, int max) {
    int choice;
    while (true) {
        std::cout << "请输入选项 (" << min << "-" << max << "): ";
        if (std::cin >> choice) {
            if (choice >= min && choice <= max) {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                return choice;
            }
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "输入无效，请重新输入！" << std::endl;
    }
}

// 获取用户输入字符串
std::string ConsoleUI::getUserInput(const std::string& prompt) {
    std::string input;
    std::cout << prompt;
    std::getline(std::cin, input);
    return StringUtils::trim(input);
}

// 打印分隔线
void ConsoleUI::printSeparator() {
    std::cout << "═══════════════════════════════════════════════════════════" << std::endl;
}

// 打印标题头
void ConsoleUI::printHeader(const std::string& title) {
    printSeparator();
    std::cout << "  " << title << std::endl;
    printSeparator();
}

// 打印页脚
void ConsoleUI::printFooter() {
    printSeparator();
}

// 打印菜谱列表
void ConsoleUI::printRecipeList(const std::vector<const Recipe*>& recipes) {
    if (recipes.empty()) {
        std::cout << "\n  没有找到相关菜谱。" << std::endl;
        return;
    }

    std::cout << "\n  找到 " << recipes.size() << " 个菜谱：" << std::endl;
    std::cout << "  ┌────┬────────────────┬────────┬────────┬──────┐" << std::endl;
    std::cout << "  │ 序号│ 菜名           │ 菜系   │ 难度   │ 时间 │" << std::endl;
    std::cout << "  ├────┼────────────────┼────────┼────────┼──────┤" << std::endl;

    for (size_t i = 0; i < recipes.size(); ++i) {
        const Recipe* recipe = recipes[i];
        std::cout << "  │ " << std::setw(2) << std::right << (i + 1) << " │ "
                  << std::setw(14) << std::left << recipe->getName().substr(0, 14) << " │ "
                  << std::setw(6) << recipe->getCuisineString() << " │ "
                  << std::setw(6) << recipe->getDifficultyString() << " │ "
                  << std::setw(3) << recipe->getTimeMinutes() << "分│" << std::endl;
    }
    std::cout << "  └────┴────────────────┴────────┴────────┴──────┘" << std::endl;
}

// 显示主菜单
void ConsoleUI::showMainMenu() {
    clearScreen();
    printSeparator();
    std::cout << "║          🍳 美食菜谱学习助手 🍳                         ║" << std::endl;
    std::cout << "║              RecipeMaster v1.0                          ║" << std::endl;
    printSeparator();
    std::cout << "\n";
    std::cout << "  [1] 🔍 搜索菜谱" << std::endl;
    std::cout << "  [2] 📋 浏览所有菜谱" << std::endl;
    std::cout << "  [3] 🎲 随机推荐" << std::endl;
    std::cout << "  [4] ⭐ 我的收藏" << std::endl;
    std::cout << "  [0] 🚪 退出程序" << std::endl;
    std::cout << "\n";
}

// 显示搜索菜单
void ConsoleUI::showSearchMenu() {
    clearScreen();
    printHeader("🔍 搜索菜谱");
}

// 显示浏览菜单
void ConsoleUI::showBrowseMenu() {
    clearScreen();
    printHeader("📋 浏览菜谱");
}

// 显示菜谱详情
void ConsoleUI::showRecipeDetails(const Recipe* recipe) {
    if (recipe == nullptr) {
        std::cout << "\n  菜谱不存在！" << std::endl;
        return;
    }

    clearScreen();
    printSeparator();
    std::cout << "  🍽️  " << recipe->getName();
    if (favoriteService->isFavorite(recipe->getId())) {
        std::cout << "  ⭐";
    }
    std::cout << std::endl;
    printSeparator();

    // 基本信息
    std::cout << "  菜系: " << recipe->getCuisineString()
              << "    难度: " << recipe->getDifficultyStars()
              << "    时间: " << recipe->getTimeMinutes() << "分钟" << std::endl;
    printSeparator();

    // 食材清单
    std::cout << "\n  【食材清单】" << std::endl;
    for (const auto& ingredient : recipe->getIngredients()) {
        std::cout << "    • " << ingredient.name;
        if (!ingredient.amount.empty()) {
            std::cout << "  " << ingredient.amount;
        }
        std::cout << std::endl;
    }

    // 制作步骤
    std::cout << "\n  【制作步骤】" << std::endl;
    const auto& steps = recipe->getSteps();
    for (size_t i = 0; i < steps.size(); ++i) {
        std::cout << "  " << std::setw(2) << (i + 1) << ". " << steps[i] << std::endl;
    }

    // 小贴士
    if (!recipe->getTips().empty()) {
        std::cout << "\n  💡 小贴士: " << recipe->getTips() << std::endl;
    }

    printFooter();
}

// 显示收藏列表
void ConsoleUI::showFavorites() {
    clearScreen();
    printHeader("⭐ 我的收藏");

    std::vector<const Recipe*> favorites = favoriteService->getAllFavorites();
    if (favorites.empty()) {
        std::cout << "\n  您还没有收藏任何菜谱。" << std::endl;
    } else {
        printRecipeList(favorites);
    }
}

// 显示随机推荐
void ConsoleUI::showRandomRecipe() {
    clearScreen();
    printHeader("🎲 随机推荐");

    const Recipe* recipe = recipeService->getRandomRecipe();
    if (recipe != nullptr) {
        std::cout << "\n  为您推荐：" << std::endl;
        showRecipeDetails(recipe);
    } else {
        std::cout << "\n  暂无菜谱可推荐。" << std::endl;
    }
}

// 处理搜索
void ConsoleUI::handleSearch() {
    showSearchMenu();

    std::string keyword = getUserInput("请输入菜名或关键词: ");
    if (keyword.empty()) {
        std::cout << "\n  搜索关键词不能为空！" << std::endl;
        waitForEnter();
        return;
    }

    std::vector<const Recipe*> results = searchService->searchByKeyword(keyword);

    clearScreen();
    printHeader("🔍 搜索结果");
    std::cout << "  关键词: " << keyword << std::endl;
    printRecipeList(results);

    if (!results.empty()) {
        std::cout << "\n  请输入序号查看详情 (0返回主菜单): ";
        int choice = getUserChoice(0, static_cast<int>(results.size()));

        if (choice > 0) {
            const Recipe* selectedRecipe = results[choice - 1];
            showRecipeDetails(selectedRecipe);

            // 详情页菜单
            std::cout << "\n  [1] " << (favoriteService->isFavorite(selectedRecipe->getId()) ? "❌ 取消收藏" : "⭐ 收藏")
                      << "  [0] ↩️ 返回" << std::endl;
            int detailChoice = getUserChoice(0, 1);

            if (detailChoice == 1) {
                favoriteService->toggleFavorite(selectedRecipe->getId());
                std::cout << "\n  " << (favoriteService->isFavorite(selectedRecipe->getId()) ? "已添加到收藏！" : "已取消收藏！") << std::endl;
                waitForEnter();
            }
        }
    } else {
        waitForEnter();
    }
}

// 处理浏览
void ConsoleUI::handleBrowse() {
    showBrowseMenu();

    std::vector<const Recipe*> allRecipes = recipeService->getAllRecipes();
    printRecipeList(allRecipes);

    if (!allRecipes.empty()) {
        std::cout << "\n  请输入序号查看详情 (0返回主菜单): ";
        int choice = getUserChoice(0, static_cast<int>(allRecipes.size()));

        if (choice > 0) {
            const Recipe* selectedRecipe = allRecipes[choice - 1];
            showRecipeDetails(selectedRecipe);

            std::cout << "\n  [1] " << (favoriteService->isFavorite(selectedRecipe->getId()) ? "❌ 取消收藏" : "⭐ 收藏")
                      << "  [0] ↩️ 返回" << std::endl;
            int detailChoice = getUserChoice(0, 1);

            if (detailChoice == 1) {
                favoriteService->toggleFavorite(selectedRecipe->getId());
                std::cout << "\n  " << (favoriteService->isFavorite(selectedRecipe->getId()) ? "已添加到收藏！" : "已取消收藏！") << std::endl;
                waitForEnter();
            }
        }
    } else {
        waitForEnter();
    }
}

// 处理随机推荐
void ConsoleUI::handleRandom() {
    showRandomRecipe();

    const Recipe* recipe = recipeService->getRandomRecipe();
    if (recipe != nullptr) {
        std::cout << "\n  [1] " << (favoriteService->isFavorite(recipe->getId()) ? "❌ 取消收藏" : "⭐ 收藏")
                  << "  [2] 🎲 再推荐一个  [0] ↩️ 返回" << std::endl;
        int choice = getUserChoice(0, 2);

        if (choice == 1) {
            favoriteService->toggleFavorite(recipe->getId());
            std::cout << "\n  " << (favoriteService->isFavorite(recipe->getId()) ? "已添加到收藏！" : "已取消收藏！") << std::endl;
            waitForEnter();
        } else if (choice == 2) {
            handleRandom();
        }
    } else {
        waitForEnter();
    }
}

// 处理收藏
void ConsoleUI::handleFavorites() {
    showFavorites();

    std::vector<const Recipe*> favorites = favoriteService->getAllFavorites();
    if (!favorites.empty()) {
        std::cout << "\n  [1-" << favorites.size() << "] 查看详情  [88] 🗑️ 清空收藏  [0] ↩️ 返回" << std::endl;
        std::cout << "请选择: ";

        int choice;
        std::cin >> choice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (choice >= 1 && choice <= static_cast<int>(favorites.size())) {
            const Recipe* selectedRecipe = favorites[choice - 1];
            showRecipeDetails(selectedRecipe);

            std::cout << "\n  [1] ❌ 取消收藏  [0] ↩️ 返回" << std::endl;
            int detailChoice = getUserChoice(0, 1);

            if (detailChoice == 1) {
                favoriteService->removeFavorite(selectedRecipe->getId());
                std::cout << "\n  已取消收藏！" << std::endl;
                waitForEnter();
            }
        } else if (choice == 88) {
            std::cout << "\n  确定要清空所有收藏吗？ (1-是 0-否): ";
            int confirm = getUserChoice(0, 1);
            if (confirm == 1) {
                favoriteService->clearAllFavorites();
                std::cout << "\n  已清空所有收藏！" << std::endl;
                waitForEnter();
            }
        }
    } else {
        waitForEnter();
    }
}

// 主循环
void ConsoleUI::run() {
    // 初始化数据
    RecipeRepository::getInstance()->initializeData();

    while (running) {
        showMainMenu();
        int choice = getUserChoice(0, 4);

        switch (choice) {
            case 1:
                handleSearch();
                break;
            case 2:
                handleBrowse();
                break;
            case 3:
                handleRandom();
                break;
            case 4:
                handleFavorites();
                break;
            case 0:
                running = false;
                clearScreen();
                std::cout << "\n  感谢使用美食菜谱学习助手，再见！\n" << std::endl;
                break;
        }
    }
}

// 停止程序
void ConsoleUI::stop() {
    running = false;
}
