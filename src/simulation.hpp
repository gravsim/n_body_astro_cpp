#pragma once
#include "body.hpp"
#include "integrators.hpp"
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
    explicit Simulation(Presenter_compute* presenter);
    ~Simulation();
    Body* get_bodies() const;
    void set_bodies(Presenter_compute* presenter) const;
    void set_body(int body_index, const Body& body) const;
    void simulate(Integrator* integrator, Presenter_compute& presenter) const;
    void print_bodies() const;
};
