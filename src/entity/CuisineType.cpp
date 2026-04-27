#include "CuisineType.h"
#include <algorithm>

namespace CuisineTypeUtils {

std::string toString(CuisineType type) {
    switch (type) {
        case CuisineType::SICHUAN: return "SICHUAN";
        case CuisineType::CANTONESE: return "CANTONESE";
        case CuisineType::SHANDONG: return "SHANDONG";
        case CuisineType::JIANGSU: return "JIANGSU";
        case CuisineType::ZHEJIANG: return "ZHEJIANG";
        case CuisineType::FUJIAN: return "FUJIAN";
        case CuisineType::HUNAN: return "HUNAN";
        case CuisineType::ANHUI: return "ANHUI";
        case CuisineType::HOME_STYLE: return "HOME_STYLE";
        default: return "UNKNOWN";
    }
}

CuisineType fromString(const std::string& str) {
    std::string upper = str;
    std::transform(upper.begin(), upper.end(), upper.begin(), ::toupper);
    
    if (upper == "SICHUAN" || upper == "川菜") return CuisineType::SICHUAN;
    if (upper == "CANTONESE" || upper == "粤菜") return CuisineType::CANTONESE;
    if (upper == "SHANDONG" || upper == "鲁菜") return CuisineType::SHANDONG;
    if (upper == "JIANGSU" || upper == "苏菜") return CuisineType::JIANGSU;
    if (upper == "ZHEJIANG" || upper == "浙菜") return CuisineType::ZHEJIANG;
    if (upper == "FUJIAN" || upper == "闽菜") return CuisineType::FUJIAN;
    if (upper == "HUNAN" || upper == "湘菜") return CuisineType::HUNAN;
    if (upper == "ANHUI" || upper == "徽菜") return CuisineType::ANHUI;
    if (upper == "HOME_STYLE" || upper == "家常菜") return CuisineType::HOME_STYLE;
    
    return CuisineType::UNKNOWN;
}

std::string toChineseString(CuisineType type) {
    switch (type) {
        case CuisineType::SICHUAN: return "川菜";
        case CuisineType::CANTONESE: return "粤菜";
        case CuisineType::SHANDONG: return "鲁菜";
        case CuisineType::JIANGSU: return "苏菜";
        case CuisineType::ZHEJIANG: return "浙菜";
        case CuisineType::FUJIAN: return "闽菜";
        case CuisineType::HUNAN: return "湘菜";
        case CuisineType::ANHUI: return "徽菜";
        case CuisineType::HOME_STYLE: return "家常菜";
        default: return "未知";
    }
}

std::string difficultyToString(DifficultyLevel level) {
    switch (level) {
        case DifficultyLevel::EASY: return "EASY";
        case DifficultyLevel::MEDIUM: return "MEDIUM";
        case DifficultyLevel::HARD: return "HARD";
        default: return "UNKNOWN";
    }
}

std::string difficultyToChineseString(DifficultyLevel level) {
    switch (level) {
        case DifficultyLevel::EASY: return "简单";
        case DifficultyLevel::MEDIUM: return "中等";
        case DifficultyLevel::HARD: return "困难";
        default: return "未知";
    }
}

std::string difficultyToStars(DifficultyLevel level) {
    switch (level) {
        case DifficultyLevel::EASY: return "⭐";
        case DifficultyLevel::MEDIUM: return "⭐⭐";
        case DifficultyLevel::HARD: return "⭐⭐⭐";
        default: return "?";
    }
}

} // namespace CuisineTypeUtils
