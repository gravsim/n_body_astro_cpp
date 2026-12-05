#pragma once
#include "body.hpp"
#include "methods.hpp"
#include "presenter.hpp"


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
    Simulation(Presenter* presenter, int bodies_number, double G, double end_time, double write_period, double timestep);
    ~Simulation();
    Body* get_bodies();
    void set_bodies(Presenter* presenter);
    void set_body(int body_index, const Body& body);
    void simulate(Integrator* integrator, Presenter& presenter);
    void print_bodies();
};
