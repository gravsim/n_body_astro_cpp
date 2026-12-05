
#include "simulation.hpp"
#include "body.hpp"
#include <fstream>
#include <iostream>

#include "presenter.hpp"


Simulation::Simulation(Presenter* presenter, int bodies_number, double G, double end_time, double write_period, double timestep):
    bodies_number(bodies_number),
    G(G),
    end_time(end_time),
    write_period(write_period),
    steps(static_cast<int>(end_time / timestep)),
    write_steps(static_cast<int>(write_period / timestep))
{
    this->bodies = new Body[bodies_number];
    this->timestep = timestep;
    set_bodies(presenter);
}


Simulation::~Simulation() {
    delete[] bodies;
}


Body *Simulation::get_bodies() {
    return bodies;
}


void Simulation::set_bodies(Presenter* presenter) {
    for (int i = 0; i < bodies_number; i++) {
        YAML::Node body_node = presenter->get_bodies_config()["body" + std::to_string(i)];
        Body body = Body(G,
            body_node["mass"].as<double>(),
        Vec2(body_node["position"][0].as<double>(), body_node["position"][1].as<double>()),
        Vec2(body_node["velocity"][0].as<double>(), body_node["velocity"][1].as<double>()));
        set_body(i, body);
    }
}


void Simulation::set_body(int body_index, const Body& body) {
    bodies[body_index] = body;
}


void Simulation::print_bodies() {
    for (int i = 0; i < bodies_number; i++) {
        std::cout << bodies[i] << "\n";
    }
}


void Simulation::simulate(Integrator* integrator, Presenter& presenter) {
    for (int step = 0; step < steps; step++) {
        integrator->make_step(bodies);
        if (step % write_steps == 0) {
            presenter.write_positions(bodies);
        }
        if (step * 100 % steps == 0) {
            std::cout << "Calculation: " << step * 100 / steps << "%\r";
        }
    }
}
