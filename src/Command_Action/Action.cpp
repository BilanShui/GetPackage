#include "Action.hpp"

namespace bilan_Action {
    Command_Action::Command_Action(int argc, char* argv[], std::string c, std::string l)
        : argc(argc), argv(argv), init(c, l)
    {
        log.log("Command_Action (Class) -> (fun)init yes");
    }

    Command_Action::~Command_Action() {}

    void Command_Action::run() {
        std::string cmd = argv[1];

        if (cmd == "--version" || cmd == "v" || cmd == "-v") {
            cmd_version.ShowVersion(data.version, data.urlversion);
            log.log(1, "获取的init->data的版本号, 传入cmdversion类");
        } 
        else if (cmd == "--help" || cmd == "-h" || cmd == "h") {
            log.log("使用命令 帮助");
            std::cout << "欢迎使用 GetPackage" << std::endl;
            std::cout << "  lp [关键词]   查看包列表 (可选关键词搜索)" << std::endl;
            std::cout << "  dp <包名>     下载指定包" << std::endl;
            std::cout << "  --help        显示帮助页面" << std::endl;
            std::cout << "  --version     显示当前版本和最新版本" << std::endl;
        } 
        else if (cmd == "lp" || cmd == "-lp") {
            //  查看包列表
            std::string keyword;
            if (argc >= 3) {
                keyword = argv[2];  // 有参数
            }
            showPackageList(keyword);
        } 
        else if (cmd == "dp" || cmd == "-dp") {
            //  下载包
            if (argc < 3) {
                std::cerr << "错误: 请指定要下载的包名" << std::endl;
                std::cout << "用法: GPK dp <包名>" << std::endl;
                return;
            }
            std::string pkgName = argv[2];
            downloadPackage(pkgName);
        } 
        else {
            log.log("使用命令 " + cmd);
            log.log("(class)Command->(fun)run->命令不存在");
            std::cerr << "命令不存在: " << cmd << std::endl;
            std::cout << "输入 GPK --help 查看帮助" << std::endl;
        }
    }

    void Command_Action::showPackageList(const std::string& keyword) {
        // 确保包列表已加载
        if (!packageListLoaded) {
            loadPackageList();
        }

        std::cout << "\n包列表:" << std::endl;
        std::cout << "----------------------------------------" << std::endl;

        bool found = false;
        bool showAll = keyword.empty() || keyword == "-" || keyword == "--";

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
    }

    void Command_Action::downloadPackage(const std::string& pkgName) {
        if (!packageListLoaded) {
            loadPackageList();
        }

        int index = findPackage(pkgName);
        if (index == -1) {
            std::cerr << "未找到包: " << pkgName << std::endl;
            return;
        }

        const auto& targetPkg = packageList[index];

        system("mkdir -p Downloaded");

        std::string downloadPath = "Downloaded/" + targetPkg.package_name;
        std::string url = targetPkg.package_Url;

        std::cout << "正在下载: " << targetPkg.package_name << std::endl;
        std::cout << "作者: " << targetPkg.package_author << std::endl;
        std::cout << "URL: " << url << std::endl;

        std::string cmd = "wget -4 -q --show-progress -O \"" + downloadPath + "\" \"" + url + "\"";
        int ret = system(cmd.c_str());

        if (ret == 0) {
            std::cout << "下载完成! 保存至: " << downloadPath << std::endl;
        } else {
            std::cerr << "下载失败，请检查网络或URL" << std::endl;
        }
    }
}