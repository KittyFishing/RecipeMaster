#ifndef DATA_LOADER_H
#define DATA_LOADER_H

#include <string>
#include "RecipeRepository.h"

class DataLoader {
public:
    // 从代码中加载初始数据
    static void loadInitialData(RecipeRepository* repository);
    
    // 辅助函数：创建菜谱
    static Recipe createRecipe(int id, const std::string& name, CuisineType cuisine,
                                DifficultyLevel difficulty, int timeMinutes);
};

#endif // DATA_LOADER_H
