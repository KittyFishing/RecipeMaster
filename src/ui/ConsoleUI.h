#ifndef CONSOLE_UI_H
#define CONSOLE_UI_H

#include <string>
#include <vector>
#include "../entity/Recipe.h"
#include "../service/RecipeService.h"
#include "../service/SearchService.h"
#include "../service/FavoriteService.h"

class ConsoleUI {
private:
    RecipeService* recipeService;
    SearchService* searchService;
    FavoriteService* favoriteService;
    bool running;
    
    // 界面方法
    void showMainMenu();
    void showSearchMenu();
    void showBrowseMenu();
    void showRecipeDetails(const Recipe* recipe);
    void showFavorites();
    void showRandomRecipe();
    void showCuisineFilterMenu();
    
    // 辅助方法
    void clearScreen();
    void waitForEnter();
    int getUserChoice(int min, int max);
    std::string getUserInput(const std::string& prompt);
    void printRecipeList(const std::vector<const Recipe*>& recipes);
    void printHeader(const std::string& title);
    void printFooter();
    void printSeparator();
    
    // 菜单选项处理
    void handleSearch();
    void handleBrowse();
    void handleRandom();
    void handleFavorites();
    
public:
    ConsoleUI();
    ~ConsoleUI();
    
    void run();  // 主循环
    void stop();
};

#endif // CONSOLE_UI_H
