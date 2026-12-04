
#include "simulation.hpp"
#include <filesystem>
#include "yaml-cpp/yaml.h"
#include "yaml_reader.hpp"
#include <fstream>


Yaml_reader::Yaml_reader(std::string& config_path, std::string& config_name) {
    this->config_path = config_path;
    this->config_name = config_name;
    YAML::Node config = YAML::LoadFile(config_path + "/" + config_name + ".yaml");
    YAML::Node case_settings = config["case_settings"];

    this->bodies_config = config["bodies"];
    this->N = case_settings["bodies_number"].as<int>();
    this->G = case_settings["gravitational_constant"].as<double>();
    this->end_time = case_settings["end_time"].as<double>();
    this->write_period = case_settings["write_period"].as<double>();
    this->timestep = case_settings["custom_time_step"].as<double>();
    this->write_steps = static_cast<int>(end_time / write_period);
    this->draw_every = case_settings["draw_every"].as<int>();
    this->integrator = case_settings["integrator"].as<std::string>();
    this->outfiles = nullptr;

    time_t timestamp;
    time(&timestamp);
    tm datetime = *localtime(&timestamp);
    char output[50];
    strftime(output, 50, "%Y-%b-%d_%H.%M.%S", &datetime);

    std::string res = "results/";
    dir_name = res + output;
}


Yaml_reader::~Yaml_reader() {
    if (outfiles != nullptr) {
        for (int i = 0; i < N; i++) {
            outfiles[i].close();
        }
        delete[] outfiles;
    }
}


void Yaml_reader::set_directory() {
    std::filesystem::create_directory(dir_name);
    std::filesystem::copy_file(config_path + "/" + config_name + ".yaml", dir_name + "/" + config_name + ".yaml", std::filesystem::copy_options::overwrite_existing);
    outfiles = new std::ofstream[N];
    for (int i = 0; i < N; i++) {
        std::string output_name = dir_name + "/body" + std::to_string(i) + ".txt";
        outfiles[i].open(output_name, std::ios_base::out);
    }
}


void Yaml_reader::set_bodies(Simulation& simulation) {
    for (int i = 0; i < N; i++) {
        YAML::Node body_node = bodies_config["body" + std::to_string(i)];
        Body body = Body(G,
            body_node["mass"].as<double>(),
        Vec2(body_node["position"][0].as<double>(), body_node["position"][1].as<double>()),
        Vec2(body_node["velocity"][0].as<double>(), body_node["velocity"][1].as<double>()));
        simulation.set_body(i, body);
    }
}
