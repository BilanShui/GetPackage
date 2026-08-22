#include "TUI.hpp"
#include <cstdio>
#include <cstdlib>

TUI::TUI()
{

}

TUI::~TUI()
{

}


/*
    main = m
    look pacakge = f
    downloaded package = d
    help = h
    eixt = q
*/
char TUI::show_page() {
        system("clear");
        std::cout << "f. 查看包\nd.下载包\nh.帮助\nq.退出" << std::endl;
        char ch = getchar();
        return ch;
}