
#include "simulation.hpp"
#include "body.hpp"
#include "parser.hpp"


Simulation::Simulation(Parser_compute* parser):
    bodies_number(parser->get_bodies_number()),
    G(parser->get_G()),
    end_time(parser->get_end_time()),
    write_period(parser->get_write_period()),
    timestep(parser->get_timestep()),
    steps(static_cast<int>(end_time / timestep)),
    write_steps(static_cast<int>(write_period / timestep))
{
    this->bodies = new Body[bodies_number];
    set_bodies(parser);
}


Simulation::~Simulation() {
    delete[] bodies;
}


Body *Simulation::get_bodies() const {
    return bodies;
}


void Simulation::set_bodies(Parser_compute* parser) const {
    for (int body_index = 0; body_index < bodies_number; body_index++) {
        set_body(body_index, parser->create_body(body_index));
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


void Simulation::simulate(Integrator* integrator, Parser_compute& parser) const {
    int old_percent = -1;
    for (int step = 0; step < steps; step++) {
        integrator->make_step(bodies);
        if (step % write_steps == 0) {
            parser.write_positions(bodies);
        }
        int percent = static_cast<int>(100LL * (step + 1) / steps);
        if (percent != old_percent) {
            std::cout << "Calculation: " << percent << "%\r" << std::flush;
            old_percent = percent;
        }
    }
}
