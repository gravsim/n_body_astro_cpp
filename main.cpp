
#include <chrono>
#include "src/presenter.hpp"
#include "src/simulation.hpp"

#include "src/mainwindow.hpp"
#include "src/vec2.hpp"

#include <QApplication>
#include <QGuiApplication>
#include <fstream>
#include <filesystem>


int draw(int argc, char *argv[], std::string& config_path, std::string& config_name) {
    std::cout << "Starting visualization.\n";
    Presenter presenter = Presenter<2>(config_path, config_name);
    int D = presenter.get_enable_3d() ? 3 : 2;
    Vec<2>** positions = new Vec<2>*[presenter.get_bodies_number()];
    for (int i = 0; i < presenter.get_bodies_number(); i++) {
        positions[i] = new Vec<2>[presenter.get_write_steps()];
    }
    presenter.read_positions_bin(positions);
    QApplication a(argc, argv);
    MainScene scene = MainScene(presenter.get_bodies_number(), presenter.get_write_steps(), presenter.get_draw_every(), positions);
    scene.resize(1280, 720);
    scene.show();

    int result = QApplication::exec();
    for (int i = 0; i < presenter.get_bodies_number(); i++) {
        delete[] positions[i];
    }
    delete[] positions;
    return result;
}


void calculate(int argc, char *argv[], std::string& config_path, std::string& config_name) {
    std::cout << "Calculating: " << config_name << "\n";
    config_path = "cases/" + config_path;
    Presenter presenter = Presenter<2>(config_path, config_name);
    presenter.set_directory_bin();
    Simulation simulation = Simulation(&presenter);
    Integrator<2>* integrator;
    if (presenter.get_integrator() == "implicit_euler") {
        integrator = new Implicit_Euler(simulation.get_bodies(), presenter.get_bodies_number(), presenter.get_timestep());
    } else if (presenter.get_integrator() == "rk2") {
        integrator = new RK2(simulation.get_bodies(), presenter.get_bodies_number(), presenter.get_timestep());
    } else if (presenter.get_integrator() == "verlet") {
        integrator = new Verlet(simulation.get_bodies(), presenter.get_bodies_number(), presenter.get_timestep());
    } else {
        integrator = new Euler(simulation.get_bodies(), presenter.get_bodies_number(), presenter.get_timestep());
    }

    std::cout << "Calculations started.\n";
    auto t1 = std::chrono::high_resolution_clock::now();
    simulation.simulate(integrator, presenter);
    auto t2 = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> ms_double = t2 - t1;
    std::cout << "Calculation time: " << ms_double.count() / 1000 << " sec\n";
    std::cout << "Calculations complete. \n";
    delete integrator;
    draw(argc, argv, presenter.get_dir_name(), config_name);
}


int main(int argc, char *argv[]) {
    std::string config_path;
    std::string config_name;
    std::cout << "Enter command (2 for help): ";
    int command;
    std::cin >> command;
    switch (command) {
        case 0:
            std::cin >> config_path >> config_name;
            calculate(argc, argv, config_path, config_name);
            break;
        case 1:
            std::cin >> config_path >> config_name;
            draw(argc, argv, config_path, config_name);
            break;
        default:
            std::cout << "Help";
    }
    // system("pause");
    return 0;
}
