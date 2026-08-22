#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include <cctype>
#include <limits>
#include "../GetHTML.hpp"
#include "../TUI/TUI.hpp"
#include "../IOFile/io.hpp"

namespace bilan_Action{
class Action{
private:
    //包翻译
    bilan_io::io IO;
    //包下载
    PackageInfo pkg;
    //TUI
    TUI tui;
    double version;
    std::string configurl;
    std::string configfile;
    std::string catalogue;
    std::string list;
    std::vector<bilan_io::PackageData> packageList;
    bool packageListLoaded = false;
public:
    //版本号, 根网址, 根保存为, 一级存储位置, 一级存储名 
    Action(const double version, std::string configurl, std::string configfile, std::string Catalogue, std::string List);
    ~Action();

    void init();
    bool TUI_Action();

    void loadPackageList();
    void loadPackageList(const std::string& keyword);
    
    int findPackage(const std::string& name);
};
}