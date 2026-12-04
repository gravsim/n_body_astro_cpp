
#include <chrono>
#include "src/yaml_reader.hpp"
#include "src/simulation.hpp"

#include "src/mainwindow.hpp"
#include "src/vec2.hpp"

#include <QApplication>
#include <QGuiApplication>
#include <fstream>


int draw(int argc, char *argv[]) {
    std::string config_path = "results/2026-Nov-15_19.30.33/";
    std::string config_name = "broucke_a1";
    Yaml_reader yaml_reader = Yaml_reader(config_path, config_name);
    Vec2** positions = new Vec2*[yaml_reader.get_N()];
    for (int i = 0; i < yaml_reader.get_N(); i++) {
        positions[i] = new Vec2[5000];
    }

    std::string str;
    double x;
    double y;
    for (int body_index = 0; body_index < yaml_reader.get_N(); body_index++) {
        std::ifstream file("results/2026-Nov-15_19.30.33/body" + std::to_string(body_index) + ".txt");
        for (int i = 0; i < 5000; i++) {
            file >> x >> y;
            positions[body_index][i].set_x(x);
            positions[body_index][i].set_y(y);
            // std::cout << positions[i] << "\n";
        }
    }

    QApplication a(argc, argv);
    MainScene scene = MainScene(yaml_reader.get_N(), 5000, positions);
    scene.resize(1280, 720);
    scene.show();

    return QApplication::exec();
    delete[] positions;
}


int main(int argc, char *argv[]) {
    // draw(argc, argv);
    std::string config_path;
    std::string config_name;
    std::cout << "Enter config_name: ";
    std::cin >> config_path >> config_name;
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
    system("pause");
    delete integrator;
    return 0;
}
