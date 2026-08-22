#include <cstdlib>
#include <iostream>
#include <fstream>
#include <ostream>
#include <string>
#include "GetHTML.hpp"
#include "TUI/TUI.hpp"
#include "IOFile/io.hpp"
#include "Action/Action.hpp"

//当前版本
const double version = 1.001;
//默认的根地址
std::string configUrl = "https://share.weiyun.com/DnLElZWG";
//下载后的文件名字 根的
std::string configFile = "DnLElZWG";
//一级子地址的文件名字
std::string  Catalogue_1 = "pkg";
std::string List_1 = "package_List.txt";

int main(void) {
    bilan_Action::Action ac = bilan_Action::Action(version,configUrl, configFile,Catalogue_1,List_1);
    ac.init();

    while(true)
    {
        if(ac.TUI_Action() == false){
            break;
        }
    }

    return 0;
}