#include "init.hpp"
#include <cstdio>
#include <fstream>

namespace bilan_Action{
    init::init(std::string catalogue, std::string list)
    :IO(catalogue, list)
    {
        this->data.Catalogue = "-1";
        this->data.configfile = "-1";
        this->data.configurl = "-1";
        this->data.version = -1;
        this->data.List = "-1";
    }
    bool init::init_data(int v, std::string url, std::string file, std::string catalogue, std::string list)
    {
        this->data.version = v;
        this->data.configurl = url;
        this->data.configfile = file;
        this->data.Catalogue = catalogue;
        this->data.List = list;

        if(init_files() == false){
            std::cerr << "init -> init_files error" << std::endl;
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
        }

        std::string cmd_configFile = "wget -q -O " + this->data.configfile + " " + this->data.configurl;
        if(system(cmd_configFile.c_str()) != 0){
            std::cerr << "configfile 下载失败" << std::endl;
            return false;
       }
        if(!pkg.loadFromFile(this->data.configfile)){
            std::cerr << "解析 configFlie 失败" << std::endl;
            return false;
        }

        std::string cmd_List_1 = "wget -q -O " + this->data.Catalogue + "/" + this->data.List + " " + pkg.getDownloadUrl();
        system("mkdir -p pkg");
        if(system(cmd_List_1.c_str()) != 0){
            std::cerr << "List_1 下载失败" << std::endl;
            return false;
        }

        pkg.print();

        if(this->data.version < pkg.getVersion()){
            std::cerr << "当前版本过小, 请前往https://github.com/BilanShui/GetPackage"<< std::endl;
        }
        else if(this->data.version == pkg.getVersion()){
            std::cerr << "版本版本正确" << std::endl;
        }
        else if(this->data.version > pkg.getVersion()){
           std::cerr << "你的版本大于官方发布" << std::endl;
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