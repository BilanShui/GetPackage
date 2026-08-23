#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include "../Logger/Logger.hpp"
namespace bilan_io{
    enum class Field {
        NAME = 0x01,
        AUTHOR = 0x02,
        URL = 0x03
    };
    struct PackageData{
        std::string package_name = "name error";
        std::string package_author = "author error";
        std::string package_Url = "url error";
        std::string Catalogue = "-1";
        std::string List = "-1";
        int height = -1;
        //检查数据是否正常, 通常是io类最后才会打上true
        bool data_bl = false;
    };
    class io{
        private:
            bilan_log::Logger log;
            std::fstream file;
            PackageData pkgd;
        public:
            io(std::string Catalogue, std::string List);
            ~io();
            //初始化数据位置
            void init(int height);
            void init(PackageData& pkgd);
            //刷新数据
            void Updated_name();
            void Updated_author();
            void Updated_url();
            //设置数据信息
            void SetData(PackageData& pkgd);
            //获取数据内容
            std::string GetName() const;
            std::string GetAuthor() const;
            std::string GetUrl() const;
            PackageData GetData() const;
            //分析x行的数据
            void OpenFile(int height);
            //你需要的数据 根据你的需求获取不同的返回内容
            void OpenFile(int height, Field file);
    };
}