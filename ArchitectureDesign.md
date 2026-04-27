# 菜谱程序软件架构设计文档

## 1. 架构概述

### 1.1 设计目标
- **模块化**：各模块职责清晰，便于维护和扩展
- **低耦合**：模块间依赖最小化
- **可测试性**：便于单元测试和集成测试
- **可移植性**：使用标准C++，支持跨平台编译

### 1.2 技术选型
- **编程语言**: C++17
- **构建工具**: CMake
- **测试框架**: 自定义简单测试框架（避免外部依赖）
- **数据存储**: 内存数据结构 + JSON文件（可选扩展）

## 2. 系统架构

### 2.1 整体架构图

```
┌─────────────────────────────────────────────────────────────────┐
│                         表示层 (Presentation)                    │
│  ┌─────────────────────────────────────────────────────────┐   │
│  │                    ConsoleUI 类                          │   │
│  │  - 负责所有用户界面展示                                  │   │
│  │  - 处理用户输入                                          │   │
│  │  - 调用业务层服务                                        │   │
│  └─────────────────────────────────────────────────────────┘   │
└─────────────────────────────────────────────────────────────────┘
                              │
                              ▼
┌─────────────────────────────────────────────────────────────────┐
│                         业务层 (Business)                        │
│  ┌──────────────┐  ┌──────────────┐  ┌──────────────────────┐  │
│  │ RecipeService│  │SearchService │  │  FavoriteService     │  │
│  │  菜谱服务    │  │  搜索服务    │  │  收藏服务            │  │
│  └──────────────┘  └──────────────┘  └──────────────────────┘  │
└─────────────────────────────────────────────────────────────────┘
                              │
                              ▼
┌─────────────────────────────────────────────────────────────────┐
│                         数据层 (Data)                            │
│  ┌──────────────┐  ┌──────────────┐  ┌──────────────────────┐  │
│  │ RecipeRepository│ │RecipeData   │  │  DataLoader          │  │
│  │  数据仓库    │  │  菜谱数据    │  │  数据加载器          │  │
│  └──────────────┘  └──────────────┘  └──────────────────────┘  │
└─────────────────────────────────────────────────────────────────┘
                              │
                              ▼
┌─────────────────────────────────────────────────────────────────┐
│                         实体层 (Entity)                          │
│  ┌──────────────┐  ┌──────────────┐  ┌──────────────────────┐  │
│  │   Recipe     │  │ Ingredient   │  │  CuisineType         │  │
│  │   菜谱实体   │  │ 食材实体     │  │  菜系枚举            │  │
│  └──────────────┘  └──────────────┘  └──────────────────────┘  │
└─────────────────────────────────────────────────────────────────┘
```

### 2.2 模块职责

| 模块 | 职责 | 对应类/文件 |
|------|------|-------------|
| 实体层 | 定义核心业务对象 | `Recipe.h`, `Ingredient.h`, `CuisineType.h` |
| 数据层 | 数据存储和访问 | `RecipeRepository.h/cpp`, `DataLoader.h/cpp` |
| 业务层 | 业务逻辑处理 | `RecipeService.h/cpp`, `SearchService.h/cpp`, `FavoriteService.h/cpp` |
| 表示层 | 用户交互界面 | `ConsoleUI.h/cpp`, `main.cpp` |
| 工具层 | 通用工具函数 | `StringUtils.h/cpp`, `MenuHelper.h/cpp` |

## 3. 详细设计

### 3.1 实体层 (Entity)

#### 3.1.1 Recipe 类
```cpp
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
    
    // Getter方法
    int getId() const;
    std::string getName() const;
    CuisineType getCuisine() const;
    DifficultyLevel getDifficulty() const;
    int getTimeMinutes() const;
    const std::vector<Ingredient>& getIngredients() const;
    const std::vector<std::string>& getSteps() const;
    std::string getTips() const;
    
    // Setter方法
    void addIngredient(const Ingredient& ingredient);
    void addStep(const std::string& step);
    void setTips(const std::string& tips);
    
    // 工具方法
    std::string getDifficultyString() const;
    std::string getCuisineString() const;
};
```

#### 3.1.2 Ingredient 结构体
```cpp
struct Ingredient {
    std::string name;    // 食材名
    std::string amount;  // 用量
    
    Ingredient(const std::string& name, const std::string& amount);
};
```

#### 3.1.3 枚举类型
```cpp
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

enum class DifficultyLevel {
    EASY = 1,      // 简单
    MEDIUM = 2,    // 中等
    HARD = 3       // 困难
};
```

### 3.2 数据层 (Data)

#### 3.2.1 RecipeRepository 类（单例模式）
```cpp
class RecipeRepository {
private:
    static RecipeRepository* instance;
    std::vector<Recipe> recipes;
    std::unordered_set<int> favorites;
    
    RecipeRepository();  // 私有构造函数
    
public:
    static RecipeRepository* getInstance();
    
    // 菜谱管理
    void addRecipe(const Recipe& recipe);
    const Recipe* getRecipeById(int id) const;
    const Recipe* getRecipeByName(const std::string& name) const;
    std::vector<const Recipe*> getAllRecipes() const;
    std::vector<const Recipe*> getRecipesByCuisine(CuisineType cuisine) const;
    
    // 收藏管理
    void addToFavorites(int recipeId);
    void removeFromFavorites(int recipeId);
    bool isFavorite(int recipeId) const;
    std::vector<const Recipe*> getFavorites() const;
    
    // 数据初始化
    void initializeData();
};
```

#### 3.2.2 DataLoader 类
```cpp
class DataLoader {
public:
    // 从代码中加载初始数据
    static void loadInitialData(RecipeRepository* repository);
    
    // 未来可扩展：从JSON文件加载
    // static void loadFromJson(RecipeRepository* repository, const std::string& filename);
};
```

### 3.3 业务层 (Business)

#### 3.3.1 RecipeService 类
```cpp
class RecipeService {
private:
    RecipeRepository* repository;
    
public:
    RecipeService();
    
    // 获取菜谱
    const Recipe* getRecipe(int id) const;
    std::vector<const Recipe*> getAllRecipes() const;
    std::vector<const Recipe*> getRecipesByCuisine(CuisineType cuisine) const;
    
    // 随机推荐
    const Recipe* getRandomRecipe() const;
};
```

#### 3.3.2 SearchService 类
```cpp
class SearchService {
private:
    RecipeRepository* repository;
    
    // 字符串相似度计算（用于模糊搜索）
    bool containsIgnoreCase(const std::string& str, const std::string& substr) const;
    
public:
    SearchService();
    
    // 精确搜索
    const Recipe* searchByExactName(const std::string& name) const;
    
    // 模糊搜索
    std::vector<const Recipe*> searchByKeyword(const std::string& keyword) const;
    
    // 多条件搜索
    std::vector<const Recipe*> search(const std::string& keyword, 
                                       CuisineType cuisine,
                                       DifficultyLevel difficulty) const;
};
```

#### 3.3.3 FavoriteService 类
```cpp
class FavoriteService {
private:
    RecipeRepository* repository;
    
public:
    FavoriteService();
    
    void addFavorite(int recipeId);
    void removeFavorite(int recipeId);
    bool isFavorite(int recipeId) const;
    std::vector<const Recipe*> getAllFavorites() const;
    void toggleFavorite(int recipeId);
};
```

### 3.4 表示层 (Presentation)

#### 3.4.1 ConsoleUI 类
```cpp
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
    
    // 辅助方法
    void clearScreen();
    void waitForEnter();
    int getUserChoice(int min, int max);
    std::string getUserInput(const std::string& prompt);
    void printRecipeList(const std::vector<const Recipe*>& recipes);
    void printHeader(const std::string& title);
    void printFooter();
    
public:
    ConsoleUI();
    ~ConsoleUI();
    
    void run();  // 主循环
    void stop();
};
```

### 3.5 工具层 (Utils)

#### 3.5.1 StringUtils
```cpp
namespace StringUtils {
    // 字符串转小写
    std::string toLower(const std::string& str);
    
    // 去除首尾空格
    std::string trim(const std::string& str);
    
    // 字符串包含检查（忽略大小写）
    bool containsIgnoreCase(const std::string& str, const std::string& substr);
    
    // 字符串分割
    std::vector<std::string> split(const std::string& str, char delimiter);
}
```

## 4. 数据流设计

### 4.1 搜索流程
```
用户输入 ──► ConsoleUI ──► SearchService.searchByKeyword()
                              │
                              ▼
                    RecipeRepository.getAllRecipes()
                              │
                              ▼
                    StringUtils.containsIgnoreCase() 遍历匹配
                              │
                              ▼
                    返回匹配结果列表 ──► ConsoleUI显示
```

### 4.2 查看详情流程
```
用户选择 ──► ConsoleUI ──► RecipeService.getRecipe(id)
                              │
                              ▼
                    RecipeRepository.getRecipeById()
                              │
                              ▼
                    返回Recipe对象 ──► ConsoleUI格式化显示
```

## 5. 目录结构

```
./build/
├── docs/                          # 文档目录
│   ├── ProductDesign.md           # 产品设计文档
│   ├── ArchitectureDesign.md      # 架构设计文档
│   └── TestDocument.md            # 测试文档
├── src/                           # 源代码目录
│   ├── main.cpp                   # 程序入口
│   ├── entity/                    # 实体层
│   │   ├── Recipe.h
│   │   ├── Recipe.cpp
│   │   ├── Ingredient.h
│   │   └── CuisineType.h
│   ├── data/                      # 数据层
│   │   ├── RecipeRepository.h
│   │   ├── RecipeRepository.cpp
│   │   └── DataLoader.h
│   │   └── DataLoader.cpp
│   ├── service/                   # 业务层
│   │   ├── RecipeService.h
│   │   ├── RecipeService.cpp
│   │   ├── SearchService.h
│   │   ├── SearchService.cpp
│   │   ├── FavoriteService.h
│   │   └── FavoriteService.cpp
│   ├── ui/                        # 表示层
│   │   ├── ConsoleUI.h
│   │   └── ConsoleUI.cpp
│   └── utils/                     # 工具层
│       ├── StringUtils.h
│       └── StringUtils.cpp
├── tests/                         # 测试代码目录
│   ├── test_main.cpp
│   ├── test_recipe.cpp
│   ├── test_search.cpp
│   └── test_repository.cpp
├── CMakeLists.txt                 # CMake构建文件
└── README.md                      # 项目说明
```

## 6. 接口设计

### 6.1 类间关系图

```
                    ┌─────────────┐
                    │  ConsoleUI  │
                    └──────┬──────┘
                           │ uses
           ┌───────────────┼───────────────┐
           ▼               ▼               ▼
    ┌────────────┐  ┌────────────┐  ┌────────────┐
    │RecipeService│  │SearchService│  │FavoriteService│
    └─────┬──────┘  └─────┬──────┘  └─────┬──────┘
          │               │               │
          └───────────────┼───────────────┘
                          ▼
                   ┌────────────┐
                   │RecipeRepository│◄──────┐
                   │  (Singleton)   │       │
                   └────────────┘       │
                          │              │
                          ▼              │
                   ┌────────────┐        │
                   │   Recipe   │◄───────┤ stores
                   └────────────┘        │
                          ▲              │
                          │              │
                   ┌────────────┐        │
                   │ Ingredient │◄───────┘
                   └────────────┘
```

### 6.2 关键接口说明

| 接口 | 输入 | 输出 | 说明 |
|------|------|------|------|
| `SearchService::searchByKeyword` | keyword: string | vector<Recipe*> | 模糊搜索菜谱 |
| `RecipeService::getRandomRecipe` | - | Recipe* | 随机获取一道菜谱 |
| `FavoriteService::toggleFavorite` | recipeId: int | - | 切换收藏状态 |
| `RecipeRepository::getInstance` | - | RecipeRepository* | 获取单例实例 |

## 7. 错误处理设计

### 7.1 错误类型
```cpp
enum class ErrorCode {
    SUCCESS = 0,
    RECIPE_NOT_FOUND = 1,
    INVALID_INPUT = 2,
    REPOSITORY_ERROR = 3,
    UNKNOWN_ERROR = 99
};
```

### 7.2 错误处理策略
- 使用返回值和输出参数传递错误信息
- UI层统一处理错误显示
- 关键操作添加日志记录（可选扩展）

## 8. 扩展性设计

### 8.1 未来可扩展功能
1. **文件持久化**：将菜谱数据保存到JSON文件
2. **用户系统**：多用户支持，个人收藏独立
3. **图片支持**：菜谱配图展示
4. **评分系统**：用户对菜谱评分
5. **导入导出**：支持菜谱数据的导入导出

### 8.2 扩展接口预留
```cpp
// DataLoader预留接口
class DataLoader {
public:
    static void loadFromJson(RecipeRepository* repo, const std::string& filename);
    static void saveToJson(RecipeRepository* repo, const std::string& filename);
};
```

---

**文档版本**: v1.0  
**编写日期**: 2026年4月1日  

