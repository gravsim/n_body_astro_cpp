
#include <filesystem>
#include "parser.hpp"
#include "error.hpp"
#include <fstream>


Parser::Parser(std::string& config_path, std::string& config_name) {
    this->config_path = config_path;
    this->config_name = config_name;
    YAML::Node config = YAML::LoadFile(config_path + "/" + config_name + ".yaml");
    YAML::Node case_settings = config["case_settings"];

    this->bodies_config = config["bodies"];
    this->bodies_number = case_settings["bodies_number"].as<int>();
    if (bodies_number <= 0) {
        throw Config_Error("bodies_number must be positive integer");
    }
    this->G = case_settings["gravitational_constant"].as<double>();
    this->enable_3d = case_settings["enable_3d"].as<bool>();
    this->dim = enable_3d ? 3 : 2;
    this->end_time = case_settings["end_time"].as<int>();
    if (end_time <= 0) {
        throw Config_Error("End time must be positive integer");
    }
    this->write_period = case_settings["write_period"].as<int>();
    if (write_period <= 0) {
        throw Config_Error("Write period must be positive integer");
    }
    this->timestep = case_settings["custom_time_step"].as<double>();
    this->write_steps = end_time / write_period;
    this->draw_every = case_settings["draw_every"].as<int>();
    if (draw_every <= 0) {
        throw Config_Error("End time must be positive integer");
    }
    this->integrator = case_settings["integrator"].as<std::string>();
}


Parser::~Parser() = default;


Body Parser::create_body(int body_index) {
    YAML::Node body_node = get_bodies_config()["body" + std::to_string(body_index)];
    Vec3 position;
    Vec3 velocity;
    if (dim == 3) {
        position = Vec3(body_node["position"][0].as<double>(), body_node["position"][1].as<double>(), body_node["position"][2].as<double>());
        velocity = Vec3(body_node["velocity"][0].as<double>(), body_node["velocity"][1].as<double>(), body_node["velocity"][2].as<double>());
    } else {
        position = Vec3(body_node["position"][0].as<double>(), body_node["position"][1].as<double>(), 0);
        velocity = Vec3(body_node["velocity"][0].as<double>(), body_node["velocity"][1].as<double>(), 0);
    }
    return Body(
            G,
            body_node["mass"].as<double>(),
            position,
            velocity
        );
}


Parser_compute::Parser_compute(std::string& config_path, std::string& config_name): Parser(config_path, config_name) {
    this->outfile = nullptr;

    time_t timestamp;
    time(&timestamp);
    tm datetime = *localtime(&timestamp);
    char date[50];
    strftime(date, 50, "%Y-%m-%d_%H.%M.%S", &datetime);
    std::string res = "results/";
    dir_name = res + config_name + "-" + date;
}


Parser_compute::~Parser_compute() {
    if (outfile != nullptr) {
        outfile->close();
        delete outfile;
    }
}


void Parser_compute::set_directory_txt() {
    std::filesystem::create_directory(dir_name);
    std::filesystem::copy_file(config_path + "/" + config_name + ".yaml", dir_name + "/" + config_name + ".yaml", std::filesystem::copy_options::overwrite_existing);
    outfile = new std::ofstream;

    std::string output_name = dir_name + "/body_positions.txt";
    outfile->open(output_name, std::ios_base::out);
}


void Parser_compute::set_directory_bin() {
    std::filesystem::create_directory(dir_name);
    std::filesystem::copy_file(config_path + "/" + config_name + ".yaml", dir_name + "/" + config_name + ".yaml", std::filesystem::copy_options::overwrite_existing);

    outfile = new std::ofstream;
    std::string output_name = dir_name + "/body_positions.bin";
    outfile->open(output_name, std::ios_base::out | std::ios::binary);
}



void Parser_compute::write_positions_txt(Body* bodies) const {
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


void Parser_compute::write_positions_bin(Body* bodies) const {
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


Parser_draw::Parser_draw(std::string& config_path, std::string& config_name): Parser(config_path, config_name) {
    positions = new Vec3*[bodies_number];
    for (int i = 0; i < get_bodies_number(); i++) {
        positions[i] = new Vec3[write_steps];
    }
}


Parser_draw::~Parser_draw() {
    for (int i = 0; i < bodies_number; i++) {
        delete[] positions[i];
    }
    delete[] positions;
}


void Parser_draw::read_positions_bin() const {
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


void Parser_draw::read_positions_txt() const {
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
