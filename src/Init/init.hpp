#pragma once
#include <string>
#include <iostream>
#include "../IOFile/io.hpp"
#include "../GetHTML.hpp"
#include "../Logger/Logger.hpp"
namespace bilan_Action{
    struct rootdata{
        double version = -1;
        double urlversion = -1;
        std::string configurl;
        std::string configfile;
        std::string Catalogue;
        std::string List;
    };

    class init{
        protected:
        bilan_log::Logger log;
        PackageInfo pkg;
        bilan_io::io IO;
        rootdata data;

        std::vector<bilan_io::PackageData> packageList;
        bool packageListLoaded = false;
        public:
        init();
        init(std::string catalogue, std::string list);
        bool init_data(double v, std::string url, std::string file, std::string catalogue, std::string list);
    
        bool init_files();
        bool loadPackageList();
        int findPackage(const std::string& name);
    };
}