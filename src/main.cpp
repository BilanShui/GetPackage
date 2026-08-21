#include <cstdlib>
#include <iostream>
#include <fstream>
#include <ostream>
#include <string>
#include "GetHTML.cpp"
#include "TUI/TUI.hpp"
#include "IOFile/io.hpp"
//当前版本
const double version = 0.001;
//默认的根地址
std::string configUrl = "https://share.weiyun.com/DnLElZWG";
//下载后的文件名字 根的
std::string configFile = "DnLElZWG";
//一级子地址的文件名字
std::string  Catalogue_1 = "pkg";
std::string List_1 = "package_List.txt";

//初始化内容
int init(PackageInfo &pkg);
//验证当前版本
int Updating_verification(PackageInfo pkg);

int main(void) {
    PackageInfo pkg;
    
    int ret = init(pkg);
    if(ret == -1){
        std::cout << "下载失败,如果无法自行解决请联系作者" << std::endl;
    }
    else if (ret == -2){
        std::cout << "解析文件失败, 无法获取后续内容" << std::endl;
    }

    TUI tui;
    tui.show_page(WINDOW_MAIN);
    return 0;
}

int init(PackageInfo &pkg)
{
    std::ifstream check(configFile);
    if (check.is_open()) {
        check.close();
        std::string rm = "rm " + configFile;
        system(rm.c_str());
    }
    
    std::string cmd = "wget -q -O " + configFile + " " + configUrl;
    if (system(cmd.c_str()) != 0) {
        std::cerr << "下载失败" << std::endl;
        return -1;
    }
    
    if (!pkg.loadFromFile(configFile)) {
        std::cerr << "解析 configFile 失败" << std::endl;
        return -2;
    }
    
    pkg.print();
    Updating_verification(pkg);

    return 0;
}

int Updating_verification(PackageInfo pkg)
{
    if(version < pkg.getVersion())
    {
        std::cout << "当前版本过小, 请前往github更新...." << std::endl;
        return 1;
    }
    else if(version == pkg.getVersion())
    {
        return 0;
    }
    else if(version > pkg.getVersion())
    {
        std::cout << "你的版本居然大于官方发行版本!!!" << std::endl;
    }
    return 0;
}