#pragma once
#include "integrators.hpp"
#include "parser.hpp"


class Simulation {
private:
    const int bodies_number;
    const double G;
    const double end_time;
    const double write_period;
    double timestep;
    const int steps;
    const int write_steps;
    Body* bodies;
public:
    explicit Simulation(Parser_compute* parser);
    ~Simulation();
    Body* get_bodies() const;
    void set_bodies(Parser_compute* parser) const;
    void set_body(int body_index, const Body& body) const;
    void simulate(Integrator* integrator, Parser_compute& parser) const;
    void print_bodies() const;
};
