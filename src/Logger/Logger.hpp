#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include <ctime>
#include <sstream>
#include <iomanip>

namespace  bilan_log
{
    class Logger{
    private:
    std::fstream file;
    std::string file_name;
    std::string mkdir_name;
    std::string GetTime();
    public:
        Logger();
        Logger(std::string file_name);
        ~Logger();

        bool init();
        bool Set_file_name(std::string file_name);

        bool log(std::string text);
        bool log(short Level, std::string text);
    };
}