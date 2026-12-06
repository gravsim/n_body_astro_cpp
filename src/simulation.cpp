
#include "simulation.hpp"
#include "body.hpp"
#include <fstream>
#include <iostream>


Simulation::Simulation(Presenter_compute* presenter):
    bodies_number(presenter->get_bodies_number()),
    G(presenter->get_G()),
    end_time(presenter->get_end_time()),
    write_period(presenter->get_write_period()),
    timestep(presenter->get_timestep()),
    steps(static_cast<int>(end_time / timestep)),
    write_steps(static_cast<int>(write_period / timestep))
{
    this->bodies = new Body[bodies_number];
    set_bodies(presenter);
}


Simulation::~Simulation() {
    delete[] bodies;
}


Body *Simulation::get_bodies() const {
    return bodies;
}


void Simulation::set_bodies(Presenter_compute* presenter) const {
    for (int i = 0; i < bodies_number; i++) {
        YAML::Node body_node = presenter->get_bodies_config()["body" + std::to_string(i)];
        Vec3 position = Vec3(body_node["position"][0].as<double>(), body_node["position"][1].as<double>(), body_node["position"][2].as<double>());
        Vec3 velocity = Vec3(body_node["velocity"][0].as<double>(), body_node["velocity"][1].as<double>(), body_node["velocity"][2].as<double>());
        Body body = Body(
            G,
            body_node["mass"].as<double>(),
            position,
            velocity
        );
        set_body(i, body);
    }
}


void Simulation::set_body(int body_index, const Body& body) const {
    bodies[body_index] = body;
}


void Simulation::print_bodies() const {
    for (int i = 0; i < bodies_number; i++) {
        std::cout << bodies[i] << "\n";
    }
}


void Simulation::simulate(Integrator* integrator, Presenter_compute& presenter) const {
    for (int step = 0; step < steps; step++) {
        integrator->make_step(bodies);
        if (step % write_steps == 0) {
            presenter.write_positions_bin(bodies);
        }
        if (step * 100 % steps == 0) {
            std::cout << "Calculation: " << step * 100 / steps << "%\r";
        }
    }
}
