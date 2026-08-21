#include <iostream>
#include <iostream>

#define WINDOW_MAIN 0x01
#define WINDOW_LOOK_PACKAGE 0x02
#define WINODW_DOWNLOADED_PACKAGE 0x03
#define WINDOW_HELP 0x04

class TUI{
private:

public:
    TUI();
    ~TUI();

    //初始化, 并且进入真正的TUI页面
    void init_TUI();
    //显示页面  int 具体的页面
    void show_page(int page);
};