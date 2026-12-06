#pragma once
#include "body.hpp"
#include "yaml-cpp/yaml.h"


template<size_t D>
class Presenter {
private:
    std::string config_path;
    std::string config_name;
    std::string dir_name;
    int bodies_number;
    double G;
    bool enable_3d;
    double end_time;
    double write_period;
    double timestep;
    int write_steps;
    int draw_every;
    std::string integrator;
    YAML::Node bodies_config;
    std::ofstream* outfile;

public:
    explicit Presenter(std::string& config_path, std::string& config_name);
    ~Presenter();
    void set_directory_bin();
    void set_directory_txt();

    void write_positions_bin(Body<D>* bodies) const;
    void write_positions_txt(Body<D>* bodies) const;

    void read_positions_bin(Vec<D>** positions) const;
    void read_positions_txt(Vec<D>** positions) const;

    int get_bodies_number() const {return bodies_number;}
    double get_G() const {return G;}
    bool get_enable_3d() const {return enable_3d;}
    double get_end_time() const {return end_time;}
    double get_write_period() const {return write_period;}
    double get_timestep() const {return timestep;}
    int get_write_steps() const {return write_steps;}
    int get_draw_every() const {return draw_every;}
    std::string get_integrator() const {return integrator;}
    std::ofstream* get_outfiles() const {return outfile;}
    std::string& get_dir_name() {return dir_name;}
    YAML::Node get_bodies_config() {return bodies_config;}
};
