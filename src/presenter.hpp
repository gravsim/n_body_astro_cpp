#pragma once
#include <iostream>

class Presenter {
private:
    int argc;
    int command;
    char** argv;
    std::string config_path;
    std::string config_name;
public:
    Presenter(int argc, char**argv);
    int draw();
    void calculate();
    int get_command();
    void read_command();
    void read_config_path();
};
