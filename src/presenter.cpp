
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
    this->end_time = case_settings["end_time"].as<double>();
    this->write_period = case_settings["write_period"].as<double>();
    this->timestep = case_settings["custom_time_step"].as<double>();
    this->write_steps = static_cast<int>(end_time / write_period);
    this->draw_every = case_settings["draw_every"].as<int>();
    this->integrator = case_settings["integrator"].as<std::string>();
    this->outfile = nullptr;

    time_t timestamp;
    time(&timestamp);
    tm datetime = *localtime(&timestamp);
    char date[50];
    strftime(date, 50, "%Y-%m-%d_%H.%M.%S", &datetime);
    std::string res = "results/";
    dir_name = res + config_name + "-" + date;
}


Presenter::~Presenter() {
    if (outfile != nullptr) {
        outfile->close();
        delete outfile;
    }
}


void Presenter::set_directory() {
    std::filesystem::create_directory(dir_name);
    std::filesystem::copy_file(config_path + "/" + config_name + ".yaml", dir_name + "/" + config_name + ".yaml", std::filesystem::copy_options::overwrite_existing);
    outfile = new std::ofstream;

    std::string output_name = dir_name + "/body_positions.txt";
    outfile->open(output_name, std::ios_base::out);
}


void Presenter::write_positions(Body* bodies) const {
    for (int i = 0; i < bodies_number; i++) {
        *outfile << bodies[i].get_position().get_x() << " " << bodies[i].get_position().get_y() << " ";
        outfile->flush();
    }
    *outfile << "\n";
}
