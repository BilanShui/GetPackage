#include <cstdlib>
#include <iostream>
#include <fstream>
#include <ostream>
#include <string>

#include "Logger/Logger.hpp"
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
    bilan_log::Logger log("log.txt");
    log.init();
    log.log(1, "进入程序");
    //无参数默认为TUI模式
    if(argc == 1)
    {
        log.log("进入TUI模式");
        bilan_Action::TUI_Action tui_ac(Catalogue_1, List_1);
        if(!tui_ac.init_data(version,configUrl,configFile,Catalogue_1,List_1))
        {
            log.log("调用TUI_Arction类 -> 父类 init -> 函数 init_data 调用出现错误!!!");
            return -1;
        }
        while(true)
        {
            if(tui_ac.off_Action() == false){
                log.log("退出TUI系统");
                break;
            }
        }
        return 0;
    }
    else
    {
    //命令参数模式解释
    bilan_Action::Command_Action cmd_ac(argc, argv, Catalogue_1, List_1);
    log.log("进入命令行模式");
    if(!cmd_ac.init_data(version,configUrl,configFile,Catalogue_1,List_1))
    {
        log.log("Command_Action类 -> 父类 init -> initdata函数出现错误");
        return -1;
    }
    cmd_ac.run();
    }
    return 0;
}