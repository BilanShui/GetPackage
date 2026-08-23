#include "Action.hpp"

namespace bilan_Action{
    Command_Action::Command_Action(int argc, char* argv[], std::string c, std::string l)
    :argc(argc), argv(argv), init(c, l)
    {

    }
    Command_Action::~Command_Action()
    {

    }

    void Command_Action::run() {
            std::string cmd = argv[1];
            std::cout << "命令: " << cmd << std::endl;
    }
}