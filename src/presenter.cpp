
#include "simulation.hpp"
#include "mainscene2d.hpp"
#include "mainscene3d.hpp"

#include <iostream>
#include <filesystem>
#include <QApplication>

#include "error.hpp"
#include "presenter.hpp"
#include "parser.hpp"


Presenter::Presenter(int argc, char** argv) : command(9) {
    this->argc = argc;
    this->argv = argv;
}


int Presenter::draw() {
    std::cout << "Starting visualization.\n";
    try {
        Parser_draw parser(config_path, config_name);
        parser.read_positions_bin();
        QApplication a(argc, argv);
        MainScene2d* scene;
        if (parser.get_dim() == 2) {
            scene = new MainScene2d(
                parser.get_dim(),
                parser.get_bodies_number(),
                parser.get_write_steps(),
                parser.get_draw_every(),
                parser.get_positions()
                );
        } else {
            scene = new MainScene3d(
                parser.get_dim(),
                parser.get_bodies_number(),
                parser.get_write_steps(),
                parser.get_draw_every(),
                parser.get_positions()
                );
        }
        scene->resize(1280, 720);
        scene->show();
        int result = QApplication::exec();
        return result;
    }
    catch (const Config_Error& error) {
        std::cerr << "Configuration error: " << error.what() << "\n";
        return 0;
    }
}


void Presenter::calculate() {
    std::cout << "Calculating: " << config_name << "\n";
    config_path = "cases/" + config_path;
    try {
        Parser_compute parser = Parser_compute(config_path, config_name);

        parser.set_directory_bin();
        Simulation simulation = Simulation(&parser);
        Integrator* integrator;
        if (parser.get_integrator() == "implicit_euler") {
            integrator = new Implicit_Euler(simulation.get_bodies(), parser.get_bodies_number(), parser.get_timestep());
        } else if (parser.get_integrator() == "rk2") {
            integrator = new RK2(simulation.get_bodies(), parser.get_bodies_number(), parser.get_timestep());
        } else if (parser.get_integrator() == "verlet") {
            integrator = new Verlet(simulation.get_bodies(), parser.get_bodies_number(), parser.get_timestep());
        } else {
            integrator = new Euler(simulation.get_bodies(), parser.get_bodies_number(), parser.get_timestep());
        }
        std::cout << "Calculations started.\n";
        auto t1 = std::chrono::high_resolution_clock::now();
        simulation.simulate(integrator, parser);
        auto t2 = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double, std::milli> ms_double = t2 - t1;
        std::cout << "Calculation time: " << ms_double.count() / 1000 << " sec\n";
        std::cout << "Calculations complete. \n";
        delete integrator;
        config_path = parser.get_dir_name();
        draw();
    }
    catch (const Config_Error& error) {
        std::cerr << "Configuration error: " << error.what() << "\n";
    }
    catch (const Calculation_error& error) {
        std::cerr << "Calculation error: " << error.what() << " in operation " << error.get_operation()  << "\n";
    }
}


int Presenter::get_command() {
    return command;
}


void Presenter::read_command() {
    std::cout << "Enter command (9 for help): ";
    std::cin >> command;
}


void Presenter::read_config_path() {
    std::cin >> config_path >> config_name;
}
