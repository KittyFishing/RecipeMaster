#!/bin/bash
# Windows 交叉编译脚本
# 需要安装 mingw-w64: sudo apt-get install g++-mingw-w64-x86-64

echo "正在检查 MinGW 编译器..."

if ! command -v x86_64-w64-mingw32-g++ &> /dev/null; then
    echo "错误: 未找到 x86_64-w64-mingw32-g++"
    echo "请安装 MinGW-w64 交叉编译器:"
    echo "  Ubuntu/Debian: sudo apt-get install g++-mingw-w64-x86-64"
    echo "  macOS: brew install mingw-w64"
    exit 1
fi

echo "找到 MinGW 编译器，开始编译..."

SOURCES="src/main.cpp \
         src/entity/Recipe.cpp \
         src/entity/CuisineType.cpp \
         src/data/RecipeRepository.cpp \
         src/data/DataLoader.cpp \
         src/service/RecipeService.cpp \
         src/service/SearchService.cpp \
         src/service/FavoriteService.cpp \
         src/ui/ConsoleUI.cpp"

# 编译 Windows 版本（静态链接）
x86_64-w64-mingw32-g++ -std=c++17 -O2 -Isrc -o RecipeMaster.exe $SOURCES -static

if [ $? -eq 0 ]; then
    echo "编译成功! 输出文件: RecipeMaster.exe"
    ls -lh RecipeMaster.exe
else
    echo "编译失败!"
    exit 1
fi
