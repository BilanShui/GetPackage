#include "Logger.hpp"
#include <cstdlib>
#include <iomanip>
#include <sstream>
namespace bilan_log
{
    Logger::Logger()
{
    this->file_name = "log.txt";
    this->mkdir_name = "Log";
}
Logger::Logger(std::string file_name)
{
    this->file_name = file_name;
    this->mkdir_name = "Log";
}
Logger::~Logger() 
{
     file.close();

}

bool Logger::init()
{
    std::string openFile = this->mkdir_name + "/" + this->file_name;
    file.open(openFile.c_str(), std::ios::app);
    if(!file.is_open())
    {
        std::string cmd = "mkdir " + mkdir_name;
        std::string cmd_1 = "touch " + mkdir_name + "/" + file_name;
        system(cmd.c_str());
        system(cmd_1.c_str());
        file.close();

        file.open(openFile.c_str(), std::ios::app);
    }
    return true;
}

bool Logger::log(std::string text)
{
    file << GetTime() << "  " << text << std::endl; 
    return true;
}

bool Logger::log(short Level, std::string text)
{
    file << GetTime() << "  " << text << "  level = " << Level << std::endl;
    return true;
}

bool Logger::Set_file_name(std::string file_name)
{
    this->file_name = file_name;
    return true;
}

std::string Logger::GetTime()
{
    std::time_t now = std::time(nullptr);
    std::tm* localTime = std::localtime(&now);
    std::stringstream ss;
    ss << std::setfill('0')
       << std::setw(2) << localTime->tm_hour << ":"
       << std::setw(2) << localTime->tm_min << ":"
       << std::setw(2) << localTime->tm_sec;

       return ss.str();
}
}