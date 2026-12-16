
#include "integrator_factory.hpp"
#include "mainscene2d.hpp"
#include "mainscene3d.hpp"

#include <iostream>
#include <QApplication>

#include "presenter.hpp"
#include "parser.hpp"


Presenter::Presenter(int argc, char** argv) : command(9) {
    this->argc = argc;
    this->argv = argv;
    if (argc >= 4) {
        set_parameters(argv);
    }
}


Presenter* Presenter::get_instance(int argc, char**argv) {
    if (ptr == nullptr) {
        ptr = new Presenter(argc, argv);
    }
    return ptr;
}


void Presenter::set_parameters(char** argv) {
    set_command(argv[1][0] - '0');
    set_config_path(argv[2]);
    set_config_name(argv[3]);
}


void Presenter::set_command(int new_command) {
    this->command = new_command;
}


void Presenter::set_config_path(char* new_config_path) {
    this->config_path = static_cast<std::string>(new_config_path);
}


void Presenter::set_config_name(char* new_config_name) {
    this->config_name = static_cast<std::string>(new_config_name);
}


int Presenter::draw() {
    std::cout << "Starting visualization.\n";
    QApplication app(argc, argv);
    Parser_draw* parser = Parser_draw::get_instance(config_path, config_name);
    parser->read_positions();
    MainScene2d* scene;
    if (parser->get_dim() == 2) {
        scene = new MainScene2d(
            parser->get_dim(),
            parser->get_bodies_number(),
            parser->get_write_steps(),
            parser->get_draw_every(),
            parser->get_positions()
            );
    } else {
        scene = new MainScene3d(
            parser->get_dim(),
            parser->get_bodies_number(),
            parser->get_write_steps(),
            parser->get_draw_every(),
            parser->get_positions()
            );
    }
    scene->resize(1280, 720);
    scene->show();
    return QApplication::exec();
}

void Presenter::print_config_info(Parser& parser) const {
    std::cout << "  Config parameters:"
    << "\n-Timestep: " <<  parser.get_timestep()
    << "\n-End_time: " <<  parser.get_end_time()
    <<  "\n-Bodies number: " <<  parser.get_bodies_number()
    << "\n-Write period: " <<  parser.get_write_period();
}


void Presenter::calculate() {
    std::cout << "Calculating: " << config_name << "\n";
    config_path = "cases/" + config_path;
    Parser_compute* parser = Parser_compute::get_instance(config_path, config_name);
    parser->set_directory();
    Integrator_Factory* factory = get_integrator_factory(parser);
    print_config_info(*parser);
    std::cout << "\nCalculations started.\n";
    double milliseconds;
    factory->run(parser, &milliseconds);
    std::cout << "Calculation time: " << milliseconds / 1000 << " sec\n";
    std::cout << "Calculations complete. \n";
    config_path = parser->get_dir_name();
}


int Presenter::get_command() const {
    return command;
}


void Presenter::read_command() {
    std::cout << "Enter command (9 for help): ";
    std::cin >> command;
}


void Presenter::read_config_path() {
    std:: cout << "Enter configuration path: ";
    std::cin >> config_path;
    std:: cout << "Enter configuration name: ";
    std::cin >> config_name;
}

Presenter* Presenter::ptr = nullptr;
