#include <cstdlib>
#include <iostream>
#include <fstream>
#include <ostream>
#include <string>

#include "Init/init.hpp"
#include "TUI_Action/Action.hpp"
#include "Command_Action/Action.hpp"

//当前版本
const double version = 1.001;
//默认的根地址
std::string configUrl = "https://share.weiyun.com/DnLElZWG";
//下载后的文件名字 根的
std::string configFile = "DnLElZWG";
//一级子地址的文件名字
std::string  Catalogue_1 = "pkg";
std::string List_1 = "package_List.txt";

int main(int argc, char* argv[]) {
    //无参数默认为TUI模式
    if(argc == 1)
    {
        bilan_Action::TUI_Action tui_ac(Catalogue_1, List_1);
        if(!tui_ac.init_data(version,configUrl,configFile,Catalogue_1,List_1))
        {
            std::cerr << "(class)TUI_Action -> (class)initinit_data -> init_data error" << std::endl;
            return -1;
        }
        while(true)
        {
            if(tui_ac.off_Action() == false){
                break;
            }
        }
        return 0;
    }
    else
    {
    //命令参数模式解释
    bilan_Action::Command_Action cmd_ac(argc, argv, Catalogue_1, List_1);
    if(!cmd_ac.init_data(version,configUrl,configFile,Catalogue_1,List_1))
    {
        std::cerr << "(class) Command_Action -> (class) init -> init_data" << std::endl;
        return -1;
    }
    cmd_ac.run();
    }
    return 0;
}