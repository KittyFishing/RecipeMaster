# RecipeMaster Makefile
# 支持 Linux 本地编译和 Windows 交叉编译

# 编译器设置
CXX_LINUX = g++
CXX_WIN = x86_64-w64-mingw32-g++

# 编译选项
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
CXXFLAGS_DEBUG = -std=c++17 -Wall -Wextra -g -O0

# 头文件路径
INCLUDES = -Isrc

# 源文件
SOURCES = src/main.cpp \
          src/entity/Recipe.cpp \
          src/entity/CuisineType.cpp \
          src/data/RecipeRepository.cpp \
          src/data/DataLoader.cpp \
          src/service/RecipeService.cpp \
          src/service/SearchService.cpp \
          src/service/FavoriteService.cpp \
          src/ui/ConsoleUI.cpp

# 测试源文件
TEST_SOURCES = tests/test_main.cpp \
               tests/test_recipe.cpp \
               tests/test_search.cpp \
               tests/test_repository.cpp \
               tests/test_cuisine_type.cpp \
               tests/test_string_utils.cpp \
               src/entity/Recipe.cpp \
               src/entity/CuisineType.cpp \
               src/data/RecipeRepository.cpp \
               src/data/DataLoader.cpp \
               src/service/RecipeService.cpp \
               src/service/SearchService.cpp \
               src/service/FavoriteService.cpp

# 目标文件
TARGET_LINUX = RecipeMaster
TARGET_WIN = RecipeMaster.exe
TARGET_TEST = RecipeMasterTests

# 默认目标
.PHONY: all clean linux windows test

all: linux

# Linux 本地编译
linux: $(TARGET_LINUX)

$(TARGET_LINUX): $(SOURCES)
	$(CXX_LINUX) $(CXXFLAGS) $(INCLUDES) -o $@ $^

# Windows 交叉编译 (需要安装 mingw-w64)
windows: $(TARGET_WIN)

$(TARGET_WIN): $(SOURCES)
	@echo "正在编译 Windows 可执行文件..."
	@if command -v $(CXX_WIN) >/dev/null 2>&1; then \
		$(CXX_WIN) $(CXXFLAGS) $(INCLUDES) -o $@ $^ -static; \
	else \
		echo "错误: 未找到 $(CXX_WIN)"; \
		echo "请安装 MinGW-w64 交叉编译器:"; \
		echo "  Ubuntu/Debian: sudo apt-get install g++-mingw-w64-x86-64"; \
		echo "  macOS: brew install mingw-w64"; \
		exit 1; \
	fi

# 测试编译
 test: $(TARGET_TEST)
	./$(TARGET_TEST)

$(TARGET_TEST): $(TEST_SOURCES)
	$(CXX_LINUX) $(CXXFLAGS) $(INCLUDES) -o $@ $^

# 调试版本
debug: CXXFLAGS = $(CXXFLAGS_DEBUG)
debug: $(TARGET_LINUX)

# 清理
clean:
	rm -f $(TARGET_LINUX) $(TARGET_WIN) $(TARGET_TEST)
	rm -rf build_dir

# 安装 (仅 Linux)
install: linux
	install -d $(DESTDIR)/usr/local/bin
	install -m 755 $(TARGET_LINUX) $(DESTDIR)/usr/local/bin/

# 帮助
help:
	@echo "RecipeMaster Makefile"
	@echo ""
	@echo "可用目标:"
	@echo "  make linux    - 编译 Linux 版本 (默认)"
	@echo "  make windows  - 编译 Windows 版本 (需要 mingw-w64)"
	@echo "  make test     - 编译并运行测试"
	@echo "  make debug    - 编译调试版本"
	@echo "  make clean    - 清理生成的文件"
	@echo "  make install  - 安装到系统 (Linux)"
	@echo "  make help     - 显示此帮助"
