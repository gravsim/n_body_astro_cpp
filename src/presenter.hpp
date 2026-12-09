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
    int get_command() const;
    void set_parameters(char** argv);
    void set_command(int new_command);
    void set_config_path(char* new_config_path);
    void set_config_name(char* new_config_name);
    void read_command();
    void read_config_path();
};
