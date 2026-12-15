#pragma once
#include <iostream>
#include "body.hpp"
#include "yaml-cpp/yaml.h"


class Parser {
protected:
    int file_mode;
    std::string config_path;
    std::string config_name;
    YAML::Node config;
    YAML::Node case_settings;
    YAML::Node bodies_config;
    static Parser* parser;
    explicit Parser(std::string& config_path, std::string& config_name, int file_mode);
    virtual ~Parser();
public:
    static Parser* get_instance(std::string& config_path, std::string& config_name, int file_mode);
    int get_file_mode() const;
    int get_bodies_number() const;
    double get_G() const;
    bool get_enable_3d() const;
    virtual unsigned int get_dim() const;
    double get_end_time() const;
    double get_write_period() const;
    double get_timestep() const;
    int get_write_steps() const;
    int get_draw_every() const;
    std::string get_integrator() const;
    YAML::Node get_bodies_config() const;
    Body create_body(int body_index) const;
    double get_circle_radius() const;
    double get_full_velocity() const;
};


class Parser_compute: public Parser {
protected:
    std::string dir_name;
    std::ofstream* outfile;
    static Parser_compute* parser_compute;
    explicit Parser_compute(std::string& config_path, std::string& config_name);
public:
    static Parser_compute* get_instance(std::string& config_path, std::string& config_name);
    ~Parser_compute() override;
    void set_directory();
    void write_positions(Body* bodies) const;

    std::ofstream* get_outfile() const {return outfile;}
    std::string& get_dir_name() {return dir_name;}
};


class Parser_draw: public Parser {
protected:
    Vec3** positions;
    static Parser_draw* parser_draw;
    explicit Parser_draw(std::string& config_path, std::string& config_name, int file_mode);
public:
    static Parser_draw* get_instance(std::string& config_path, std::string& config_name);
    ~Parser_draw() override;

    Vec3** get_positions() const {return positions;}
    void read_positions() const;
};

