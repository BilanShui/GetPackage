#pragma once
#include <iostream>
#include <string>

#include "../Logger/Logger.hpp"

class CMDVersion{
    private:

    public:
        CMDVersion();
        ~CMDVersion();

        void ShowVersion(double verison, double urlversion);
};