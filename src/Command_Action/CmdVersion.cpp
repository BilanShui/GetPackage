#include "CmdVersion.hpp"

CMDVersion::CMDVersion()
{

}

CMDVersion::~CMDVersion()
{

}

void CMDVersion::ShowVersion(double verison, double urlversion)
{
     std::cout << "当前版本:" << verison << std::endl;
     std::cout << "最新版本:" << urlversion << std::endl;
}