#pragma once
#include <iostream>
#include <string>
#include "../Init/init.hpp"
#include "CmdVersion.hpp"

namespace bilan_Action {
    class Command_Action : public init {
    private:
        int argc;
        char** argv;

        CMDVersion cmd_version;

        void showPackageList(const std::string& keyword);
        void downloadPackage(const std::string& pkgName);

    public:
        Command_Action(int argc, char* argv[], std::string c, std::string l);
        ~Command_Action();

        void run();
    };
}