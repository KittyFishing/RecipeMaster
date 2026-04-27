#ifndef RECIPE_H
#define RECIPE_H

#include <string>
#include <vector>
#include "CuisineType.h"
#include "Ingredient.h"

class Recipe {
private:
    int id;                          // 唯一标识
    std::string name;                // 菜名
    CuisineType cuisine;             // 菜系
    DifficultyLevel difficulty;      // 难度等级
    int timeMinutes;                 // 制作时间（分钟）
    std::vector<Ingredient> ingredients;  // 食材列表
    std::vector<std::string> steps;  // 制作步骤
    std::string tips;                // 小贴士

public:
    // 构造函数
    Recipe(int id, const std::string& name, CuisineType cuisine,
           DifficultyLevel difficulty, int timeMinutes);
    
    // 默认构造函数
    Recipe() : id(0), cuisine(CuisineType::UNKNOWN), 
               difficulty(DifficultyLevel::EASY), timeMinutes(0) {}
    
    // Getter方法
    int getId() const { return id; }
    std::string getName() const { return name; }
    CuisineType getCuisine() const { return cuisine; }
    DifficultyLevel getDifficulty() const { return difficulty; }
    int getTimeMinutes() const { return timeMinutes; }
    const std::vector<Ingredient>& getIngredients() const { return ingredients; }
    const std::vector<std::string>& getSteps() const { return steps; }
    std::string getTips() const { return tips; }
    
    // Setter方法
    void setName(const std::string& newName) { name = newName; }
    void setCuisine(CuisineType newCuisine) { cuisine = newCuisine; }
    void setDifficulty(DifficultyLevel newDifficulty) { difficulty = newDifficulty; }
    void setTimeMinutes(int minutes) { timeMinutes = minutes; }
    void addIngredient(const Ingredient& ingredient);
    void addStep(const std::string& step);
    void setTips(const std::string& newTips) { tips = newTips; }
    
    // 工具方法
    std::string getDifficultyString() const;
    std::string getCuisineString() const;
    std::string getDifficultyStars() const;
};

#endif // RECIPE_H
