# 美食菜谱学习助手 (RecipeMaster)

## 项目简介

美食菜谱学习助手是一个基于命令行的菜谱查询程序，帮助用户学习各种菜肴的制作方法。

## 功能特性

- 🔍 **菜谱搜索**：支持通过菜名、食材、菜系进行模糊搜索
- 📋 **浏览菜谱**：查看所有内置菜谱列表
- 🎲 **随机推荐**：随机推荐一道菜谱
- ⭐ **收藏功能**：收藏喜欢的菜谱，方便下次查看
- 🏷️ **多菜系支持**：川菜、粤菜、鲁菜、苏菜、浙菜、闽菜、湘菜、徽菜、家常菜

## 内置菜谱

程序内置了10道经典菜谱：
1. 番茄炒蛋（家常菜，简单）
2. 宫保鸡丁（川菜，中等）
3. 麻婆豆腐（川菜，中等）
4. 糖醋排骨（家常菜，中等）
5. 清蒸鲈鱼（粤菜，中等）
6. 红烧肉（家常菜，困难）
7. 酸辣土豆丝（川菜，简单）
8. 蛋炒饭（家常菜，简单）
9. 西红柿牛腩（家常菜，中等）
10. 蒜蓉西兰花（家常菜，简单）

## 编译说明

### 环境要求
- C++17 兼容的编译器（GCC 7+、Clang 5+、MSVC 2017+）
- CMake 3.10 或更高版本

### 编译步骤

#### Linux/macOS
```bash
cd RecipeMaster
mkdir -p build_dir
cd build_dir
cmake ..
make
```

#### Windows (MinGW)
```bash
cd RecipeMaster
mkdir build_dir
cd build_dir
cmake .. -G "MinGW Makefiles"
mingw32-make
```

#### Windows (Visual Studio)
```bash
cd RecipeMaster
mkdir build_dir
cd build_dir
cmake .. -G "Visual Studio 16 2019"
cmake --build . --config Release
```

## 运行程序

编译完成后，运行可执行文件：

```bash
./RecipeMaster
```

## 使用说明

1. 启动程序后，显示主菜单
2. 输入数字选择功能：
   - 1: 搜索菜谱
   - 2: 浏览所有菜谱
   - 3: 随机推荐
   - 4: 我的收藏
   - 0: 退出程序
3. 按照提示进行操作即可

## 项目结构

```
./RecipeMaster/
├── docs/                    # 文档目录
│   ├── ProductDesign.md     # 产品设计文档
│   ├── ArchitectureDesign.md # 架构设计文档
│   └── TestDocument.md      # 测试文档
├── src/                     # 源代码目录
│   ├── entity/              # 实体层（Recipe, Ingredient等）
│   ├── data/                # 数据层（Repository, DataLoader）
│   ├── service/             # 业务层（RecipeService, SearchService等）
│   ├── ui/                  # 表示层（ConsoleUI）
│   ├── utils/               # 工具层（StringUtils）
│   └── main.cpp             # 程序入口
├── tests/                   # 测试代码目录
├── CMakeLists.txt           # CMake构建文件
└── README.md                # 项目说明
```

## 架构设计

项目采用分层架构设计：
- **实体层**：定义核心业务对象（Recipe, Ingredient等）
- **数据层**：负责数据存储和访问
- **业务层**：处理业务逻辑
- **表示层**：处理用户交互
- **工具层**：提供通用工具函数

## 测试

运行测试：
```bash
cd RecipeMaster/build_dir
./RecipeMasterTests
```

## 许可证

MIT License

