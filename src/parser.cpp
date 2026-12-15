
#include <filesystem>
#include "parser.hpp"
#include "error.hpp"
#include <fstream>


Parser::Parser(std::string& config_path, std::string& config_name, int file_mode = 1) {
    this->file_mode = file_mode;
    this->config_path = config_path;
    this->config_name = config_name;
    this->config = YAML::LoadFile(config_path + "/" + config_name + ".yaml");
    this->case_settings = config["case_settings"];
    this->bodies_config = config["bodies"];
}


Parser* Parser::get_instance(std::string& config_path, std::string& config_name, int file_mode = 1) {
    if (parser == nullptr) {
        parser = new Parser(config_path, config_name, file_mode);
    }
    return parser;
}


int Parser::get_file_mode() const {return file_mode;}
double Parser::get_G() const {return case_settings["gravitational_constant"].as<double>();}
bool Parser::get_enable_3d() const {return case_settings["enable_3d"].as<bool>();}
unsigned int Parser::get_dim() const {return case_settings["enable_3d"].as<bool>() ? 3 : 2;}
double Parser::get_timestep() const {return case_settings["custom_time_step"].as<double>();}
std::string Parser::get_integrator() const {return case_settings["integrator"].as<std::string>();}
YAML::Node Parser::get_bodies_config() const {return bodies_config;}


int Parser::get_bodies_number() const {
    int bodies_number = case_settings["bodies_number"].as<int>();
    if (bodies_number <= 0) {
        throw Config_Error("bodies_number must be positive integer");
    }
    return bodies_number;
}

double Parser::get_end_time() const {
    int end_time = case_settings["end_time"].as<int>();
    if (end_time <= 0) {
        throw Config_Error("End time must be positive integer");
    }
    return end_time;
}


double Parser::get_write_period() const {
    int write_period = case_settings["write_period"].as<int>();
    if (write_period <= 0) {
        throw Config_Error("Write period must be positive integer");
    }
    return write_period;
}



int Parser::get_write_steps() const {
    return case_settings["end_time"].as<int>() / case_settings["write_period"].as<int>();
}


double Parser::get_circle_radius() const {
    try {
        return case_settings["circle_radius"].as<double>();
    }
    catch (YAML::InvalidNode&) {
        return 0;
    }
}


double Parser::get_full_velocity() const {
    try {
        return case_settings["full_velocity"].as<double>();
    }
    catch (YAML::InvalidNode&) {
        return 0;
    }
}


int Parser::get_draw_every() const {
    int draw_every = case_settings["draw_every"].as<int>();
    if (draw_every <= 0) {
        throw Config_Error("End time must be positive integer");
    }
    return draw_every;
}


Parser::~Parser() = default;


Body Parser::create_body(int body_index) const {
    YAML::Node body_node = get_bodies_config()["body" + std::to_string(body_index)];
    Vec3 position;
    Vec3 velocity;
    if (get_dim() == 3) {
        position = Vec3(body_node["position"][0].as<double>(), body_node["position"][1].as<double>(), body_node["position"][2].as<double>());
        velocity = Vec3(body_node["velocity"][0].as<double>(), body_node["velocity"][1].as<double>(), body_node["velocity"][2].as<double>());
    } else {
        position = Vec3(body_node["position"][0].as<double>(), body_node["position"][1].as<double>(), 0);
        velocity = Vec3(body_node["velocity"][0].as<double>(), body_node["velocity"][1].as<double>(), 0);
    }
    return Body(
            get_G(),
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
    dir_name = "results/" + config_name + "-" + date;
}


Parser_compute* Parser_compute::get_instance(std::string& config_path, std::string& config_name) {
    if (parser_compute == nullptr) {
        parser_compute = new Parser_compute(config_path, config_name);
    }
    return parser_compute;
}


Parser_compute::~Parser_compute() {
    if (outfile != nullptr) {
        outfile->close();
        delete outfile;
    }
}


void Parser_compute::set_directory() {
    std::filesystem::create_directory(dir_name);
    std::filesystem::copy_file(config_path + "/" + config_name + ".yaml", dir_name + "/" + config_name + ".yaml", std::filesystem::copy_options::overwrite_existing);
    outfile = new std::ofstream;
    std::string output_name = dir_name + "/body_positions";
    switch (file_mode) {
        case 0:
            output_name += ".txt";
            outfile->open(output_name, std::ios_base::out);
            break;
        case 1:
            output_name += ".bin";
            outfile->open(output_name, std::ios_base::out | std::ios::binary);
        default:
            break;
    }
}


void Parser_compute::write_positions(Body* bodies) const {
    switch (file_mode) {
        case 0:
            for (int i = 0; i < get_bodies_number(); i++) {
                if (get_dim() == 2) {
                    *outfile << bodies[i].get_position().x() << " " << bodies[i].get_position().y() << " ";
                } else {
                    *outfile << bodies[i].get_position().x() << " " << bodies[i].get_position().y() << " " << bodies[i].get_position().z() << " ";
                }
                outfile->flush();
            }
            *outfile << "\n";
            break;
        case 1:
            for (int i = 0; i < get_bodies_number(); i++) {
                if (get_dim() == 2) {
                    double position[2] = {bodies[i].get_position().x(), bodies[i].get_position().y()};
                    outfile->write(reinterpret_cast<const char*>(position), sizeof position);
                } else {
                    double position[3] = {bodies[i].get_position().x(), bodies[i].get_position().y(), bodies[i].get_position().z()};
                    outfile->write(reinterpret_cast<const char*>(position), sizeof position);
                }
            }
            outfile->flush();
        default:
            break;
    }
}


Parser_draw::Parser_draw(std::string& config_path, std::string& config_name, int file_mode = 1): Parser(config_path, config_name, file_mode) {
    positions = new Vec3*[get_bodies_number()];
    for (int i = 0; i < get_bodies_number(); i++) {
        positions[i] = new Vec3[get_write_steps()];
    }
}


Parser_draw* Parser_draw::get_instance(std::string& config_path, std::string& config_name) {
    if (parser_draw == nullptr) {
        parser_draw = new Parser_draw(config_path, config_name);
    }
    return parser_draw;
}



Parser_draw::~Parser_draw() {
    for (int i = 0; i < get_bodies_number(); i++) {
        delete[] positions[i];
    }
    delete[] positions;
}


void Parser_draw::read_positions() const {
    switch (file_mode) {
        case 0: {
            double x;
            double y;
            double z;
            std::ifstream file(config_path + "/body_positions.txt");
            for (int i = 0; i < get_write_steps(); i++) {
                for (int body_index = 0; body_index < get_bodies_number(); body_index++) {
                    if (get_dim() == 2) {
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
            break;
            }
        case 1: {
            std::ifstream file(config_path + "/body_positions.bin", std::ios::binary);
            for (int i = 0; i < get_write_steps(); i++) {
                for (int body_index = 0; body_index < get_bodies_number(); body_index++) {
                    if (get_dim() == 2) {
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
            break;
        }
        default:
            break;
    }

}

Parser* Parser::parser = nullptr;
Parser_draw* Parser_draw::parser_draw = nullptr;
Parser_compute* Parser_compute::parser_compute = nullptr;
