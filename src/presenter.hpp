#pragma once
#include "body.hpp"
#include "yaml-cpp/yaml.h"


class Presenter {
protected:
    std::string config_path;
    std::string config_name;
    int bodies_number;
    double G;
    bool enable_3d;
    unsigned int dim;
    double end_time;
    double write_period;
    double timestep;
    int write_steps;
    int draw_every;
    std::string integrator;
    YAML::Node bodies_config;
public:
    explicit Presenter(std::string& config_path, std::string& config_name);
    virtual ~Presenter();

    int get_bodies_number() const {return bodies_number;}
    double get_G() const {return G;}
    bool get_enable_3d() const {return enable_3d;}
    unsigned int get_dim() const {return dim;}
    double get_end_time() const {return end_time;}
    double get_write_period() const {return write_period;}
    double get_timestep() const {return timestep;}
    int get_write_steps() const {return write_steps;}
    int get_draw_every() const {return draw_every;}
    std::string get_integrator() const {return integrator;}
    YAML::Node get_bodies_config() {return bodies_config;}
};


class Presenter_compute: public Presenter {
protected:
    std::string dir_name;
    std::ofstream* outfile;
public:
    explicit Presenter_compute(std::string& config_path, std::string& config_name);
    ~Presenter_compute() override;
    void set_directory_bin();
    void set_directory_txt();

    void write_positions_bin(Body* bodies) const;
    void write_positions_txt(Body* bodies) const;

    std::ofstream* get_outfile() const {return outfile;}
    std::string& get_dir_name() {return dir_name;}
};


class Presenter_draw: public Presenter {
protected:
    Vec3** positions;
public:
    explicit Presenter_draw(std::string& config_path, std::string& config_name);
    ~Presenter_draw() override;

    Vec3** get_positions() const {return positions;}
    void read_positions_bin() const;
    void read_positions_txt() const;
};

