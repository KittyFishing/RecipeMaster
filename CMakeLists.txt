cmake_minimum_required(VERSION 3.10)
project(RecipeMaster VERSION 1.0 LANGUAGES CXX)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 添加编译选项
if(MSVC)
    add_compile_options(/W4 /utf-8)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# 源文件列表
set(SOURCES
    src/main.cpp
    src/entity/Recipe.cpp
    src/entity/CuisineType.cpp
    src/data/RecipeRepository.cpp
    src/data/DataLoader.cpp
    src/service/RecipeService.cpp
    src/service/SearchService.cpp
    src/service/FavoriteService.cpp
    src/ui/ConsoleUI.cpp
)

# 头文件目录
include_directories(src)

# 创建可执行文件
add_executable(RecipeMaster ${SOURCES})

# 安装目标
install(TARGETS RecipeMaster DESTINATION bin)

# 测试相关
enable_testing()

# 测试可执行文件
set(TEST_SOURCES
    tests/test_main.cpp
    tests/test_cuisine_type.cpp
    tests/test_string_utils.cpp
    tests/test_recipe.cpp
    tests/test_search.cpp
    tests/test_repository.cpp
    src/entity/Recipe.cpp
    src/entity/CuisineType.cpp
    src/data/RecipeRepository.cpp
    src/data/DataLoader.cpp
    src/service/RecipeService.cpp
    src/service/SearchService.cpp
    src/service/FavoriteService.cpp
)

add_executable(RecipeMasterTests ${TEST_SOURCES})
add_test(NAME RecipeMasterTests COMMAND RecipeMasterTests)
