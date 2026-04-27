#ifndef STRING_UTILS_H
#define STRING_UTILS_H

#include <string>
#include <vector>
#include <algorithm>
#include <cctype>

namespace StringUtils {

// 字符串转小写
inline std::string toLower(const std::string& str) {
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(), 
                   [](unsigned char c){ return std::tolower(c); });
    return result;
}

// 去除首尾空格
inline std::string trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\n\r");
    if (first == std::string::npos) return "";
    size_t last = str.find_last_not_of(" \t\n\r");
    return str.substr(first, last - first + 1);
}

// 字符串包含检查（忽略大小写）
inline bool containsIgnoreCase(const std::string& str, const std::string& substr) {
    if (substr.empty()) return true;
    if (str.empty()) return false;
    
    std::string lowerStr = toLower(str);
    std::string lowerSubstr = toLower(substr);
    return lowerStr.find(lowerSubstr) != std::string::npos;
}

// 字符串分割
inline std::vector<std::string> split(const std::string& str, char delimiter) {
    std::vector<std::string> tokens;
    std::string token;
    size_t start = 0;
    size_t end = str.find(delimiter);
    
    while (end != std::string::npos) {
        token = str.substr(start, end - start);
        if (!token.empty()) {
            tokens.push_back(trim(token));
        }
        start = end + 1;
        end = str.find(delimiter, start);
    }
    
    token = str.substr(start);
    if (!token.empty()) {
        tokens.push_back(trim(token));
    }
    
    return tokens;
}

// 字符串是否以指定前缀开头（忽略大小写）
inline bool startsWithIgnoreCase(const std::string& str, const std::string& prefix) {
    if (prefix.length() > str.length()) return false;
    std::string lowerStr = toLower(str.substr(0, prefix.length()));
    std::string lowerPrefix = toLower(prefix);
    return lowerStr == lowerPrefix;
}

} // namespace StringUtils

#endif // STRING_UTILS_H
