#pragma once
#include "body.hpp"
#include "methods.hpp"
#include "presenter.hpp"

template<size_t D>
class Simulation {
private:
    const int bodies_number;
    const double G;
    const double end_time;
    const double write_period;
    double timestep;
    const int steps;
    const int write_steps;
    Body<D>* bodies;
public:
    explicit Simulation(Presenter<D>* presenter);
    ~Simulation();
    Body<D>* get_bodies() const;
    void set_bodies(Presenter<D>* presenter) const;
    void set_body(int body_index, const Body<D>& body) const;
    void simulate(Integrator<D>* integrator, Presenter<D>& presenter) const;
    void print_bodies() const;
};
