
#include <chrono>
#include "src/yaml_reader.hpp"
#include "src/simulation.hpp"

#include "src/mainwindow.hpp"
#include "src/vec2.hpp"

#include <QApplication>
#include <QGuiApplication>
#include <fstream>


int draw(int argc, char *argv[], std::string& config_path, std::string& config_name) {
    Yaml_reader yaml_reader = Yaml_reader(config_path, config_name);
    Vec2** positions = new Vec2*[yaml_reader.get_N()];
    for (int i = 0; i < yaml_reader.get_N(); i++) {
        positions[i] = new Vec2[yaml_reader.get_steps()];
    }
    std::string str;
    double x;
    double y;
    for (int body_index = 0; body_index < yaml_reader.get_N(); body_index++) {
        std::ifstream file(config_path + "/body" + std::to_string(body_index) + ".txt");
        std::cout << yaml_reader.get_steps();
        for (int i = 0; i < yaml_reader.get_steps(); i++) {
            file >> x >> y;
            positions[body_index][i].set_x(x);
            positions[body_index][i].set_y(y);
            // std::cout << positions[body_index][i];
        }
    }
    QApplication a(argc, argv);
    MainScene scene = MainScene(yaml_reader.get_N(), yaml_reader.get_steps(), yaml_reader.get_draw_every(), positions);
    scene.resize(1280, 720);
    scene.show();

    int result = QApplication::exec();
    for (int i = 0; i < yaml_reader.get_N(); i++) {
        delete[] positions[i];
    }
    delete[] positions;
    return result;
}



void calculate(int argc, char *argv[], std::string& config_path, std::string& config_name) {
    std::cout << "Calculating: " << config_name << "\n";
    config_path = "cases/" + config_path;
    Yaml_reader yaml_reader = Yaml_reader(config_path, config_name);
    yaml_reader.set_directory();
    Simulation simulation = Simulation(
        yaml_reader.get_N(),
        yaml_reader.get_G(),
        yaml_reader.get_end_time(),
        yaml_reader.get_write_period(),
        yaml_reader.get_timestep()
        );
    yaml_reader.set_bodies(simulation);

    Integrator* integrator;
    if (yaml_reader.get_integrator() == "euler") {
        integrator = new Euler(simulation.get_bodies(), yaml_reader.get_N(), yaml_reader.get_timestep());
    } else if (yaml_reader.get_integrator() == "implicit_euler") {
        integrator = new Implicit_Euler(simulation.get_bodies(), yaml_reader.get_N(), yaml_reader.get_timestep());
    } else if (yaml_reader.get_integrator() == "rk2") {
        integrator = new RK2(simulation.get_bodies(), yaml_reader.get_N(), yaml_reader.get_timestep());
    } else if (yaml_reader.get_integrator() == "verlet") {
        integrator = new Verlet(simulation.get_bodies(), yaml_reader.get_N(), yaml_reader.get_timestep());
    } else {
        integrator = new Euler(simulation.get_bodies(), yaml_reader.get_N(), yaml_reader.get_timestep());
    }

    std::cout << "Calculation_started.\n";
    auto t1 = std::chrono::high_resolution_clock::now();
    simulation.simulate(integrator, yaml_reader.get_outfiles());
    auto t2 = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> ms_double = t2 - t1;
    std::cout << "Calculation time: " << ms_double.count() / 1000 << " sec\n";
    std::cout << "Calculation complete. \n";
    delete integrator;
    draw(argc, argv, yaml_reader.get_dir_name(), config_name);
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
