
#include "simulation.hpp"
#include "body.hpp"
#include <fstream>
#include <iostream>

#include "presenter.hpp"


template<size_t D>
Simulation<D>::Simulation(Presenter<D>* presenter):
    bodies_number(presenter->get_bodies_number()),
    G(presenter->get_G()),
    end_time(presenter->get_end_time()),
    write_period(presenter->get_write_period()),
    timestep(presenter->get_timestep()),
    steps(static_cast<int>(end_time / timestep)),
    write_steps(static_cast<int>(write_period / timestep))
{
    this->bodies = new Body<D>[bodies_number];
    set_bodies(presenter);
}


template<size_t D>
Simulation<D>::~Simulation() {
    delete[] bodies;
}


template<size_t D>
Body<D> *Simulation<D>::get_bodies() const {
    return bodies;
}


template<size_t D>
void Simulation<D>::set_bodies(Presenter<D>* presenter) const {
    for (int i = 0; i < bodies_number; i++) {
        YAML::Node body_node = presenter->get_bodies_config()["body" + std::to_string(i)];
        Vec<D> position;
        Vec<D> velocity;
        for (int j = 0; j < D; j++) {
            position.set_coord(j, body_node["position"][j].as<double>());
            velocity.set_coord(j, body_node["velocity"][j].as<double>());
        }
        Body<D> body = Body<D>(
            G,
            body_node["mass"].as<double>(),
            position,
            velocity
        );
        set_body(i, body);
    }
}


template<size_t D>
void Simulation<D>::set_body(int body_index, const Body<D>& body) const {
    bodies[body_index] = body;
}


template<size_t D>
void Simulation<D>::print_bodies() const {
    for (int i = 0; i < bodies_number; i++) {
        std::cout << bodies[i] << "\n";
    }
}


template<size_t D>
void Simulation<D>::simulate(Integrator<D>* integrator, Presenter<D>& presenter) const {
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


template class Simulation<2>;
template class Simulation<3>;
