#pragma once
#include <iostream>
#include <string>
#include "../Init/init.hpp"
namespace bilan_Action{
    class Command_Action : public init{
    private:
        int argc;
        char** argv;
    public:
        Command_Action(int argc, char* argv[], std::string c, std::string l);
        ~Command_Action();

        void run();
    };
}