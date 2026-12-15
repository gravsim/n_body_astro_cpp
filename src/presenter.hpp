#pragma once
#include <iostream>
#include "parser.hpp"



class Presenter {
private:
    int command;
    int argc;
    char** argv;
    std::string config_path;
    std::string config_name;
    Presenter(int argc, char**argv);
    static Presenter* ptr;
public:
    static Presenter* get_instance(int argc, char**argv);
    int draw();
    void calculate();
    int get_command() const;
    void set_parameters(char** argv);
    void set_command(int new_command);
    void set_config_path(char* new_config_path);
    void set_config_name(char* new_config_name);
    void read_command();
    void read_config_path();
    void print_config_info(Parser& parser) const;
};


