#include "Action.hpp"
#include <cstdio>
#include <cstdlib>
#include <fstream>

namespace bilan_Action{

TUI_Action::TUI_Action(std::string c, std::string l)
:init(c, l) 
{

}

TUI_Action::~TUI_Action() {}

void TUI_Action::print()
{
    //显示内容
    //公告, 版本
    std::cout << "公告:" << pkg.getAnnouncement() << std::endl;
    std::cout << "当前版本:" << data.version << std::endl;
    std::cout << "最新版本" << pkg.getVersion() << std::endl;
}

bool TUI_Action::off_Action()
{
    system("clear");
    print();
    getchar();
    char ch = this->tui.show_page();
    
    switch(ch){
        case 'f': {
            std::cout << "=== 查看包列表 ===" << std::endl;
            std::cout << "输入关键词搜索 (直接回车显示全部, -开头显示全部): ";
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::string keyword;
            std::getline(std::cin, keyword);
            
            std::cout << "\n包列表:" << std::endl;
            std::cout << "----------------------------------------" << std::endl;
            
            bool found = false;
            bool showAll = keyword.empty() || keyword[0] == '-';
            
            for (const auto& pkg : packageList) {
                bool match = false;
                if (showAll) {
                    match = true;
                } else {
                    std::string name = pkg.package_name;
                    std::string key = keyword;
                    for (auto& c : name) c = std::tolower(c);
                    for (auto& c : key) c = std::tolower(c);
                    if (name.find(key) == 0) {
                        match = true;
                    }
                }
                
                if (match && !pkg.package_name.empty() && pkg.package_name != "name error") {
                    std::cout << "  " << pkg.package_name 
                              << " (作者: " << pkg.package_author << ")" << std::endl;
                    found = true;
                }
            }
            
            if (!found) {
                std::cout << "  没有找到匹配的包" << std::endl;
            }
            
            std::cout << "----------------------------------------" << std::endl;
            std::cout << "按回车返回主菜单..." << std::endl;
            std::cin.get();
            break;
        }
        case 'd': {
            std::cout << "=== 下载包 ===" << std::endl;
            std::cout << "请输入要下载的包名: ";
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::string pkgName;
            std::getline(std::cin, pkgName);
            
            if (pkgName.empty()) {
                std::cout << "包名不能为空" << std::endl;
                std::cout << "按回车返回..." << std::endl;
                std::cin.get();
                break;
            }
            
            int index = findPackage(pkgName);
            if (index == -1) {
                std::cout << "未找到包: " << pkgName << std::endl;
                std::cout << "按回车返回..." << std::endl;
                std::cin.get();
                break;
            }
            
            const auto& targetPkg = packageList[index];
            
            system("mkdir -p Downloaded");
            
            std::string downloadPath = "Downloaded/" + targetPkg.package_name;
            std::string url = targetPkg.package_Url;
            
            std::cout << "正在下载: " << targetPkg.package_name << std::endl;
            std::cout << "作者: " << targetPkg.package_author << std::endl;
            std::cout << "URL: " << url << std::endl;
            std::cout << std::endl;
            
            std::string cmd = "wget -4 -q --show-progress -O \"" + downloadPath + "\" \"" + url + "\"";
            int ret = system(cmd.c_str());
            
            if (ret == 0) {
                std::cout << "\n✅ 下载完成! 保存至: " << downloadPath << std::endl;
            } else {
                std::cout << "\n❌ 下载失败，请检查网络或URL" << std::endl;
            }
            
            std::cout << "按回车返回..." << std::endl;
            std::cin.get();
            break;
        }
        case 'h': {
            std::cout << "  首先, 感谢你有耐心查看这个帮助" << std::endl;
            std::cout << "  1.你可以在知道有什么包的时候, 直接使用输入d然后输入你需要的包名字,下载就可以了" << std::endl;
            std::cout << "  2.如果你不知道, 也可以先通过输入f 查看都有什么包" << std::endl;
            std::cout << "\n     目前她还只是一个测试版本, 只有最基本的功能, 如果反响不错, 我会继续更新的, 你可以在README.md找到我的联系方式" << std::endl;
            std::cout << "\n(e结束, 其他返回主菜单)> ";
            char Ch;
            std::cin >> Ch;
            if (Ch == 'e' || Ch == 'E') {
                exit(0);
            }
            break;
        }
        case 'q': {
            exit(0);
            return false;
        }
        default: {
            break;
        }
    }
    return true;
}

}