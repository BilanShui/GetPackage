#include "TUI.hpp"
#include <cstdio>
#include <cstdlib>

TUI::TUI()
{
    init_TUI();
}

TUI::~TUI()
{

}

void TUI::init_TUI()
{
    std::cout << std::endl << "按下任意按键进入...";
    getchar();

    system("clear");
}

void TUI::show_page(int page) {
    switch (page) {
        case WINDOW_MAIN: {
            system("clear");
            std::cout << "请选择：" << std::endl;
            std::cout << "f. 查看包列表" << std::endl;
            std::cout << "h. 安装包" << std::endl;
            std::cout << "q. 退出" << std::endl;
            std::cout << "|_________>>>>";
            break;
        }
        case WINDOW_LOOK_PACKAGE: {
            // 包列表
            system("clear");
            break;
        }
        case WINODW_DOWNLOADED_PACKAGE: {
            // 包下载
            system("clear");
            break;
        }
        case WINDOW_HELP: {
            // 帮助
            system("clear");
            break;
        }
        default:
            break;
    }
}