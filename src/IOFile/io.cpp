#include "io.hpp"
#include <cstddef>
#include <string>

namespace bilan_io {

    io::io(std::string Catalogue, std::string List)
    :log("log.txt")
    {
        this->pkgd.Catalogue = Catalogue;
        this->pkgd.List = List;
        log.init();
        log.log(1, "进入io类, 完成log日志初始化");
    }
    io::~io() {
        file.close();
    }

    void io::init(int height) {
        //默认获取 height 行的内容
        OpenFile(height);
    }
    void io::init(PackageData& pkgd) {
        //直接获取外部的数据
        this->pkgd = pkgd;
    }

    void io::Updated_name() {
        OpenFile(this->pkgd.height, Field::NAME);
    }
    void io::Updated_author() {
        OpenFile(this->pkgd.height, Field::AUTHOR);
    }
    void io::Updated_url() {
        OpenFile(this->pkgd.height, Field::URL);
    }

    void io::SetData(PackageData& pkgd) {
        this->pkgd = pkgd;
    }

    std::string io::GetName() const { 
        return this->pkgd.package_name; 
    }
    std::string io::GetAuthor() const { 
        return this->pkgd.package_author; 
    }
    std::string io::GetUrl() const { 
        return this->pkgd.package_Url; 
    }

    PackageData io::GetData() const {
        return pkgd;
    }

    void io::OpenFile(int height) { 
        this->pkgd.height = height;
        //安全验证
        if(this->pkgd.Catalogue == "-1" || this->pkgd.List == "-1")
        {
            std::cout<<"文件数据出现问题无法进行下一步...."<<std::endl;
            this->pkgd.data_bl = false;
            return;
        }

        std::string filePath = this->pkgd.Catalogue + "/" + this->pkgd.List;
        
        //打开文件
        this->file.open(filePath,std::ios::in);
        if(!this->file.is_open())
        {
            std::cout<<"无法解析文件"<<std::endl;
            this->pkgd.data_bl = false;
            return;
        }

        std::string line;
        int currentline = 0;
        bool found = false;

        while(std::getline(this->file, line))
        {
            currentline++;
            if(currentline == height)
            {
                found = true;
                //判断本行是否有内容
                if(line.empty() || line.find("//") == 0)
                {
                    this->pkgd.data_bl = false;
                    break;
                }
                //解释第一个内容: 包名
                size_t pos1 = line.find(':');
                if(pos1 == std::string::npos)
                {
                    //没有冒号说明结构错误直接退出
                    this->pkgd.data_bl = false;
                    break;
                }
                //解释第二个内容: 作者名
                size_t pos2 = line.find(':', pos1 + 1);
                if(pos2 == std::string::npos)
                {
                    //第二个位置没有冒号结构错误
                    this->pkgd.data_bl = false;
                    break;
                }
                //解释第三个内容: 指向链接
                size_t pos3 = line.find(';', pos2 + 1);
                if(pos3 == std::string::npos)
                {
                    //第三个未知没分号结构错误
                    this->pkgd.data_bl = false;
                    break;
                }
                //依次获取3个内容的的数据
                this->pkgd.package_name = line.substr(0,pos1);
                this->pkgd.package_author = line.substr(pos1+1,pos2 - pos1-1);
                this->pkgd.package_Url = line.substr(pos2+1, pos3- pos2-1);
                //解释成功关闭流, 并且退出循环
                this->file.close();
                this->pkgd.data_bl = true;
                break;
            }
        }
        if (!found) {
        this->pkgd.data_bl = false;
        }
    }

    void io::OpenFile(int height, Field file) { 
        this->pkgd.height = height;
        //安全验证
        if(this->pkgd.Catalogue == "-1" || this->pkgd.List == "-1")
        {
            std::cout<<"文件数据出现问题无法进行下一步...."<<std::endl;
            this->pkgd.data_bl = false;
            return;
        }

        std::string filePath = this->pkgd.Catalogue + "/" + this->pkgd.List;
        
        //打开文件
        this->file.open(filePath,std::ios::in);
        if(!this->file.is_open())
        {
            std::cout<<"无法解析文件"<<std::endl;
            this->pkgd.data_bl = false;
            return;
        }

        std::string line;
        int currentline = 0;
        bool found = false;

        while(std::getline(this->file, line))
        {
            currentline++;
            if(currentline == height)
            {
                found = true;
                //判断本行是否有内容
                if(line.empty() || line.find("//") == 0)
                {
                    this->pkgd.data_bl = false;
                    break;
                }
                //解释第一个内容: 包名
                size_t pos1 = line.find(':');
                if(pos1 == std::string::npos)
                {
                    //没有冒号说明结构错误直接退出
                    this->pkgd.data_bl = false;
                    break;
                }
                //解释第二个内容: 作者名
                size_t pos2 = line.find(':', pos1 + 1);
                if(pos2 == std::string::npos)
                {
                    //第二个位置没有冒号结构错误
                    this->pkgd.data_bl = false;
                    break;
                }
                //解释第三个内容: 指向链接
                size_t pos3 = line.find(';', pos2 + 1);
                if(pos3 == std::string::npos)
                {
                    //第三个未知没分号结构错误
                    this->pkgd.data_bl = false;
                    break;
                }
                //依次获取3个内容的的数据
                if(file == Field::NAME)
                {
                this->pkgd.package_name = line.substr(0,pos1);
                }
                else if(file == Field::AUTHOR)
                {
                this->pkgd.package_author = line.substr(pos1+1,pos2 - pos1-1);
                }
                else if(file == Field::URL)
                {
                this->pkgd.package_Url = line.substr(pos2+1, pos3- pos2-1);
                }
                //解释成功关闭流, 并且退出循环
                this->file.close();
                this->pkgd.data_bl = true;
                break;
            }
        }
        if (!found) {
        this->pkgd.data_bl = false;
    }
    }

}