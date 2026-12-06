
#include "simulation.hpp"
#include <filesystem>
#include "yaml-cpp/yaml.h"
#include "presenter.hpp"
#include <fstream>


Presenter::Presenter(std::string& config_path, std::string& config_name) {
    this->config_path = config_path;
    this->config_name = config_name;
    YAML::Node config = YAML::LoadFile(config_path + "/" + config_name + ".yaml");
    YAML::Node case_settings = config["case_settings"];

    this->bodies_config = config["bodies"];
    this->bodies_number = case_settings["bodies_number"].as<int>();
    this->G = case_settings["gravitational_constant"].as<double>();
    this->enable_3d = case_settings["enable_3d"].as<bool>();
    this->dim = enable_3d ? 3 : 2;
    this->end_time = case_settings["end_time"].as<double>();
    this->write_period = case_settings["write_period"].as<double>();
    this->timestep = case_settings["custom_time_step"].as<double>();
    this->write_steps = static_cast<int>(end_time / write_period);
    this->draw_every = case_settings["draw_every"].as<int>();
    this->integrator = case_settings["integrator"].as<std::string>();
}


Presenter::~Presenter() = default;


Presenter_compute::Presenter_compute(std::string& config_path, std::string& config_name): Presenter(config_path, config_name) {
    this->outfile = nullptr;

    time_t timestamp;
    time(&timestamp);
    tm datetime = *localtime(&timestamp);
    char date[50];
    strftime(date, 50, "%Y-%m-%d_%H.%M.%S", &datetime);
    std::string res = "results/";
    dir_name = res + config_name + "-" + date;
}


Presenter_compute::~Presenter_compute() {
    if (outfile != nullptr) {
        outfile->close();
        delete outfile;
    }
}


void Presenter_compute::set_directory_txt() {
    std::filesystem::create_directory(dir_name);
    std::filesystem::copy_file(config_path + "/" + config_name + ".yaml", dir_name + "/" + config_name + ".yaml", std::filesystem::copy_options::overwrite_existing);
    outfile = new std::ofstream;

    std::string output_name = dir_name + "/body_positions.txt";
    outfile->open(output_name, std::ios_base::out);
}


void Presenter_compute::set_directory_bin() {
    std::filesystem::create_directory(dir_name);
    std::filesystem::copy_file(config_path + "/" + config_name + ".yaml", dir_name + "/" + config_name + ".yaml", std::filesystem::copy_options::overwrite_existing);

    outfile = new std::ofstream;
    std::string output_name = dir_name + "/body_positions.bin";
    outfile->open(output_name, std::ios_base::out | std::ios::binary);
}



void Presenter_compute::write_positions_txt(Body* bodies) const {
    for (int i = 0; i < bodies_number; i++) {
        if (dim == 2) {
            *outfile << bodies[i].get_position().x() << " " << bodies[i].get_position().y() << " ";
        } else {
            *outfile << bodies[i].get_position().x() << " " << bodies[i].get_position().y() << " " << bodies[i].get_position().z() << " ";
        }

        outfile->flush();
    }
    *outfile << "\n";
}


void Presenter_compute::write_positions_bin(Body* bodies) const {
    for (int i = 0; i < bodies_number; i++) {
        if (dim == 2) {
            double position[2] = {bodies[i].get_position().x(), bodies[i].get_position().y()};
            outfile->write(reinterpret_cast<const char*>(position), sizeof position);
        } else {
            double position[3] = {bodies[i].get_position().x(), bodies[i].get_position().y(), bodies[i].get_position().z()};
            outfile->write(reinterpret_cast<const char*>(position), sizeof position);
        }
    }
    outfile->flush();
}


Presenter_draw::Presenter_draw(std::string& config_path, std::string& config_name): Presenter(config_path, config_name) {
    positions = new Vec3*[bodies_number];
    for (int i = 0; i < get_bodies_number(); i++) {
        positions[i] = new Vec3[write_steps];
    }
}


Presenter_draw::~Presenter_draw() {
    for (int i = 0; i < bodies_number; i++) {
        delete[] positions[i];
    }
    delete[] positions;
}


void Presenter_draw::read_positions_bin() const {
    std::ifstream file(config_path + "/body_positions.bin", std::ios::binary);
    for (int i = 0; i < write_steps; i++) {
        for (int body_index = 0; body_index < bodies_number; body_index++) {
            if (dim == 2) {
                double position[2];
                file.read(reinterpret_cast<char*>(position), sizeof position);
                positions[body_index][i].set_x(position[0]);
                positions[body_index][i].set_y(position[1]);
            } else {
                double position[3];
                file.read(reinterpret_cast<char*>(position), sizeof position);
                positions[body_index][i].set_x(position[0]);
                positions[body_index][i].set_y(position[1]);
                positions[body_index][i].set_z(position[2]);
            }
        }
    }
    file.close();
}


void Presenter_draw::read_positions_txt() const {
    double x;
    double y;
    double z;
    std::ifstream file(config_path + "/body_positions.txt");
    for (int i = 0; i < write_steps; i++) {
        for (int body_index = 0; body_index < bodies_number; body_index++) {
            if (dim == 2) {
                file >> x >> y;
                positions[body_index][i].set_x(x);
                positions[body_index][i].set_y(y);
            } else {
                file >> x >> y >> z;
                positions[body_index][i].set_x(x);
                positions[body_index][i].set_y(y);
                positions[body_index][i].set_z(z);
            }
        }
    }
    file.close();
}
