#include "init.hpp"
#include <cstdio>
#include <fstream>
namespace bilan_Action{
    init::init(std::string catalogue, std::string list)
    :IO(catalogue, list), log("log.txt")
    {
        this->data.Catalogue = "-1";
        this->data.configfile = "-1";
        this->data.configurl = "-1";
        this->data.version = -1;
        this->data.List = "-1";
        log.init();
        log.log(3,"init类初始化完成");
    }
    bool init::init_data(double v, std::string url, std::string file, std::string catalogue, std::string list)
    {
        this->data.version = v;
        this->data.configurl = url;
        this->data.configfile = file;
        this->data.Catalogue = catalogue;
        this->data.List = list;
        log.log(2, "init类>init_data函数>>>开始初始化");
        if(init_files() == false){
            log.log(3, "init类>init_data函数>init_files函数>根解释出现问题");
            return false;
        }
        else 
        {
            loadPackageList();
            std::cout << "输入任意按键进入>" << std::endl;
            getchar();
        }
        return true;
    }

    bool init::init_files()
    {
        std::ifstream check(this->data.configfile);
        if(check.is_open()){
           check.close();
            std::string cmd = "rm " + this->data.configfile;
            system(cmd.c_str());
            log.log(1, "发现之前的缓存, 清理");
        }

        std::string cmd_configFile = "wget -4 -q -O " + this->data.configfile + " " + this->data.configurl;
        if(system(cmd_configFile.c_str()) != 0){
            log.log(3, "根下载失败, 无法进行后续解析");
            return false;
       }
        if(!pkg.loadFromFile(this->data.configfile)){
            log.log(3, "解析根失败, 无法进入中转, 无法后续");
            return false;
        }

        std::string cmd_List_1 = "wget -4 -q -O " + this->data.Catalogue + "/" + this->data.List + " " + pkg.getDownloadUrl();
        system("mkdir -p pkg");
        if(system(cmd_List_1.c_str()) != 0){
            std::cerr << "List_1 下载失败" << std::endl;
            log.log(3, "无法下载中转后续");
            return false;
        }

        pkg.print();
        std::cout << "当前版本:" << data.version << std::endl;
        if(this->data.version == pkg.getVersion()){
            std::cerr << "版本版本正确" << std::endl;
            log.log(3, "版本确认正确");
        }
        else if(this->data.version < pkg.getVersion()){
            std::cerr << "当前版本过小, 请前往https://github.com/BilanShui/GetPackage"<< std::endl;
            log.log(3, "版本过小"); 
        }

        else if(this->data.version > pkg.getVersion()){
           std::cerr << "你的版本大于官方发布" << std::endl;
            log.log(3, "版本大于官方");
        }
            return true;
    }

    bool init::loadPackageList()
    {
        packageList.clear();
    
        int lineNum = 1;
        while (true) {
            IO.init(lineNum);
            bilan_io::PackageData pkg = IO.GetData();
            
            if (!pkg.data_bl || pkg.package_name.empty() || pkg.package_name == "name error") {
                break;
            }
            
            packageList.push_back(pkg);
            lineNum++;
        }
    
        packageListLoaded = true;
        std::cout << "已加载 " << packageList.size() << " 个包到内存" << std::endl;
        return true;
    }
    int init::findPackage(const std::string& name)
    {
        if (!packageListLoaded) {
            loadPackageList();
        }
        
        for (size_t i = 0; i < packageList.size(); i++) {
            if (packageList[i].package_name == name) {
            return static_cast<int>(i);
            }
        }
        return -1;
    }
}