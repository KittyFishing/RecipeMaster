#include <iostream>
#include "ui/ConsoleUI.h"

int main() {
    std::cout << "正在启动美食菜谱学习助手..." << std::endl;
    
    ConsoleUI ui;
    ui.run();
    
    return 0;
}
