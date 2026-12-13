
#include "integrators.hpp"


Integrator::Integrator(Parser_compute* parser):
    bodies_number(parser->get_bodies_number()),
    G(parser->get_G()),
    end_time(parser->get_end_time()),
    write_period(parser->get_write_period()),
    timestep(parser->get_timestep()),
    steps(static_cast<int>(end_time / timestep)),
    write_steps(static_cast<int>(write_period / timestep)),
    parser(parser),
    local_error(0),
    error(0)
{
    this->bodies = new Body[bodies_number];
    set_bodies();
}



Integrator::~Integrator() {
    delete[] bodies;
}


Body *Integrator::get_bodies() const {
    return bodies;
}


void Integrator::set_bodies() const {
    for (int body_index = 0; body_index < bodies_number; body_index++) {
        set_body(body_index, parser->create_body(body_index));
    }
}


void Integrator::set_body(int body_index, const Body& body) const {
    bodies[body_index] = body;
}


void Integrator::print_bodies() const {
    for (int i = 0; i < bodies_number; i++) {
        std::cout << bodies[i] << "\n";
    }
}


void Integrator::simulate() {
    int old_percent = -1;
    for (int step = 0; step < steps; step++) {
        if (!double_equal(parser->get_full_velocity(), 0)) {
            update_error(step);
        }
        make_step();
        if (step % write_steps == 0) {
            parser->write_positions(bodies);
        }
        int percent = static_cast<int>(100LL * (step + 1) / steps);
        if (percent != old_percent) {
            if (!double_equal(parser->get_full_velocity(), 0)) {
                std::cout << "Calculation: " << percent << "%, Local error: " << local_error << "m, Error: " << error << "m"
            << std::string(30, ' ') << " \r" << std::flush;
            } else {
                std::cout << "Calculation: " << percent << "%\r" << std::flush;
            }
            old_percent = percent;
        }
    }
}


void Integrator::update_error(int step) {
    double v = parser->get_full_velocity();
    double R = parser->get_circle_radius();
    double t = step * timestep;
    Vec3 pos = Vec3(R * std::cos(v * t / R), R * std::sin(v * t / R), 0);
    local_error = (bodies[0].get_position() - pos).get_norm();
    error += local_error;
}



Euler::Euler(Parser_compute* parser): Integrator(parser) {
    this->accelerations = new Vec3[bodies_number];
}


Euler::~Euler() {
    delete[] accelerations;
}


void Euler::make_step() {
    for (int i = 0; i < this->bodies_number; i++) {
        accelerations[i] = Vec3();
    }
    for (int i = 0; i < this->bodies_number; i++) {
        for (int j = 0; j < i; j++) {
            Vec3 force = get_force(bodies[i], bodies[j]);
            accelerations[i] += force * bodies[j].get_force_parameter();
            accelerations[j] -= force * bodies[i].get_force_parameter();
        }
    }
    for (int i = 0; i < this->bodies_number; i++) {
        bodies[i].add_position(bodies[i].get_velocity() * this->timestep);
        bodies[i].add_velocity(accelerations[i] * this->timestep);
    }
}


Semi_Implicit_Euler::Semi_Implicit_Euler(Parser_compute* parser): Integrator(parser) {}


void Semi_Implicit_Euler::make_step() {
    for (int i = 0; i < this->bodies_number; i++) {
        for (int j = 0; j < i; j++) {
            Vec3 force = get_force(bodies[i], bodies[j]);
            bodies[i].add_velocity(force * bodies[j].get_force_parameter() * this->timestep);
            bodies[j].add_velocity(-force * bodies[i].get_force_parameter() * this->timestep);
        }
    }
    for (int i = 0; i < this->bodies_number; i++) {
        bodies[i].add_position(bodies[i].get_velocity() * this->timestep);
    }
}


RK2::RK2(Parser_compute* parser): Integrator(parser) {
    this->half_positions = new Vec3[bodies_number];
    this->half_velocities = new Vec3[bodies_number];
}


RK2::~RK2() {
    delete[] half_positions;
    delete[] half_velocities;
}


void RK2::make_step() {
    for (int i = 0; i < this->bodies_number; i++) {
        half_positions[i] = bodies[i].get_position();
        half_velocities[i] = bodies[i].get_velocity();
    }
    for (int i = 0; i < this->bodies_number; i++) {
        for (int j = 0; j < i; j++) {
            Vec3 force = get_inv_distance2(half_positions[i], half_positions[j]);
            half_velocities[i] += force * bodies[j].get_force_parameter() * this->timestep / 2;
            half_velocities[j] -= force * bodies[i].get_force_parameter() * this->timestep / 2;
        }
    }
    for (int i = 0; i < this->bodies_number; i++) {
        half_positions[i] = bodies[i].get_position() + bodies[i].get_velocity() * this->timestep / 2;
    }
    for (int i = 0; i < this->bodies_number; i++) {
        for (int j = 0; j < i; j++) {
            Vec3 force = get_inv_distance2(half_positions[i], half_positions[j]);
            bodies[i].add_velocity(force * bodies[j].get_force_parameter() * this->timestep);
            bodies[j].add_velocity(-force * bodies[i].get_force_parameter() * this->timestep);
        }
    }
    for (int i = 0; i < this->bodies_number; i++) {
        bodies[i].set_position(bodies[i].get_position() + half_velocities[i] * this->timestep);
    }
}


Verlet::Verlet(Parser_compute* parser): Integrator(parser) {
    this->old_positions = new Vec3[bodies_number];
    this->accelerations = new Vec3[bodies_number];
    for (int i = 0; i < bodies_number; i++) {
        for (int j = 0; j < i; j++) {
            Vec3 force = get_inv_distance2(bodies[i].get_position(), bodies[j].get_position());
            accelerations[i] += force * bodies[j].get_force_parameter();
            accelerations[j] -= force * bodies[i].get_force_parameter();
        }
    }
    for (int i = 0; i < bodies_number; i++) {
        this->old_positions[i] =
            bodies[i].get_position() - bodies[i].get_velocity() * timestep
        + timestep * timestep / 2 * accelerations[i];
    }
}


Verlet::~Verlet() {
    delete[] old_positions;
    delete[] accelerations;
}


void Verlet::make_step() {
    for (int i = 0; i < this->bodies_number; i++) {
        accelerations[i] = Vec3();
    }
    for (int i = 0; i < this->bodies_number; i++) {
        for (int j = 0; j < i; j++) {
            Vec3 force = get_inv_distance2(bodies[i].get_position(), bodies[j].get_position());
            accelerations[i] += force * bodies[j].get_force_parameter();
            accelerations[j] -= force * bodies[i].get_force_parameter();
        }
    }
    for (int i = 0; i < this->bodies_number; i++) {
        Vec3 current = bodies[i].get_position();
        bodies[i].set_position(2 * bodies[i].get_position() - old_positions[i] + accelerations[i] * this->timestep * this->timestep);
        old_positions[i] = current;
    }
}
