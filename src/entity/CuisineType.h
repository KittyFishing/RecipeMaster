#ifndef CUISINE_TYPE_H
#define CUISINE_TYPE_H

#include <string>

// 菜系枚举
enum class CuisineType {
    SICHUAN,     // 川菜
    CANTONESE,   // 粤菜
    SHANDONG,    // 鲁菜
    JIANGSU,     // 苏菜
    ZHEJIANG,    // 浙菜
    FUJIAN,      // 闽菜
    HUNAN,       // 湘菜
    ANHUI,       // 徽菜
    HOME_STYLE,  // 家常菜
    UNKNOWN
};

// 难度等级枚举
enum class DifficultyLevel {
    EASY = 1,      // 简单
    MEDIUM = 2,    // 中等
    HARD = 3       // 困难
};

// 枚举转换工具函数
namespace CuisineTypeUtils {
    std::string toString(CuisineType type);
    CuisineType fromString(const std::string& str);
    std::string toChineseString(CuisineType type);
    
    std::string difficultyToString(DifficultyLevel level);
    std::string difficultyToChineseString(DifficultyLevel level);
    std::string difficultyToStars(DifficultyLevel level);
}

#endif // CUISINE_TYPE_H
