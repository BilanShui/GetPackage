#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include <cctype>
#include <limits>
#include "../GetHTML.hpp"
#include "../Init/init.hpp"
#include "../TUI/TUI.hpp"
#include "../IOFile/io.hpp"

namespace bilan_Action{
class TUI_Action : public init{
private:
    //TUI
    TUI tui;
public:
    TUI_Action(std::string c, std::string l);
    ~TUI_Action();

    void print();
    bool off_Action();
};
}