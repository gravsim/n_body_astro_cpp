
#include "methods.hpp"
#include <cmath>
#include "vec2.hpp"
#include "body.hpp"


template<size_t D>
Integrator<D>::Integrator(Body<D>* bodies, int bodies_number, double timestep):
    bodies_number(bodies_number),
    timestep(timestep) {}


template<size_t D>
Euler<D>::Euler(Body<D>* bodies, int bodies_number, double timestep): Integrator<D>(bodies, bodies_number, timestep) {
    this->accelerations = new Vec<D>[bodies_number];
}


template<size_t D>
Euler<D>::~Euler() {
    delete[] accelerations;
}


template<size_t D>
void Euler<D>::make_step(Body<D>* bodies) {
    for (int i = 0; i < this->bodies_number; i++) {
        accelerations[i] = Vec<D>();
    }
    for (int i = 0; i < this->bodies_number; i++) {
        for (int j = 0; j < i; j++) {
            Vec<D> force = get_force(bodies[i], bodies[j]);
            accelerations[i] += force * bodies[j].get_force_parameter();
            accelerations[j] -= force * bodies[i].get_force_parameter();
        }
    }
    for (int i = 0; i < this->bodies_number; i++) {
        bodies[i].add_position(bodies[i].get_velocity() * this->timestep);
        bodies[i].add_velocity(accelerations[i] * this->timestep);
    }
}


template<size_t D>
Implicit_Euler<D>::Implicit_Euler(Body<D>* bodies, int bodies_number, double timestep): Integrator<D>(bodies, bodies_number, timestep) {}


template<size_t D>
void Implicit_Euler<D>::make_step(Body<D>* bodies) {
    for (int i = 0; i < this->bodies_number; i++) {
        for (int j = 0; j < i; j++) {
            Vec<D> force = get_force(bodies[i], bodies[j]);
            bodies[i].add_velocity(force * bodies[j].get_force_parameter() * this->timestep);
            bodies[j].add_velocity(-force * bodies[i].get_force_parameter() * this->timestep);
        }
    }
    for (int i = 0; i < this->bodies_number; i++) {
        bodies[i].add_position(bodies[i].get_velocity() * this->timestep);
    }
}


template<size_t D>
RK2<D>::RK2(Body<D>* bodies, int bodies_number, double timestep): Integrator<D>(bodies, bodies_number, timestep) {
    this->half_positions = new Vec<D>[bodies_number];
    this->half_velocities = new Vec<D>[bodies_number];
}


template<size_t D>
RK2<D>::~RK2() {
    delete[] half_positions;
    delete[] half_velocities;
}


template<size_t D>
void RK2<D>::make_step(Body<D>* bodies) {
    for (int i = 0; i < this->bodies_number; i++) {
        half_positions[i] = bodies[i].get_position();
        half_velocities[i] = bodies[i].get_velocity();
    }
    for (int i = 0; i < this->bodies_number; i++) {
        for (int j = 0; j < i; j++) {
            Vec<D> force = get_force_pos(half_positions[i], half_positions[j]);
            half_velocities[i] += force * bodies[j].get_force_parameter() * this->timestep / 2;
            half_velocities[j] -= force * bodies[i].get_force_parameter() * this->timestep / 2;
        }
    }
    for (int i = 0; i < this->bodies_number; i++) {
        half_positions[i] = bodies[i].get_position() + bodies[i].get_velocity() * this->timestep / 2;
    }
    for (int i = 0; i < this->bodies_number; i++) {
        for (int j = 0; j < i; j++) {
            Vec<D> force = get_force_pos(half_positions[i], half_positions[j]);
            bodies[i].add_velocity(force * bodies[j].get_force_parameter() * this->timestep);
            bodies[j].add_velocity(-force * bodies[i].get_force_parameter() * this->timestep);
        }
    }
    for (int i = 0; i < this->bodies_number; i++) {
        bodies[i].set_position(bodies[i].get_position() + half_velocities[i] * this->timestep);
    }
}


template<size_t D>
Verlet<D>::Verlet(Body<D>* bodies, int bodies_number, double timestep): Integrator<D>(bodies, bodies_number, timestep) {
    this->old_positions = new Vec<D>[bodies_number];
    this->accelerations = new Vec<D>[bodies_number];
    for (int i = 0; i < bodies_number; i++) {
        for (int j = 0; j < i; j++) {
            Vec<D> force = get_force_pos(bodies[i].get_position(), bodies[j].get_position());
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


template<size_t D>
Verlet<D>::~Verlet() {
    delete[] old_positions;
    delete[] accelerations;
}


template<size_t D>
void Verlet<D>::make_step(Body<D>* bodies) {
    for (int i = 0; i < this->bodies_number; i++) {
        accelerations[i] = Vec<D>();
    }
    for (int i = 0; i < this->bodies_number; i++) {
        for (int j = 0; j < i; j++) {
            Vec<D> force = get_force_pos(bodies[i].get_position(), bodies[j].get_position());
            accelerations[i] += force * bodies[j].get_force_parameter();
            accelerations[j] -= force * bodies[i].get_force_parameter();
        }
    }
    for (int i = 0; i < this->bodies_number; i++) {
        Vec<D> current = bodies[i].get_position();
        bodies[i].set_position(2 * bodies[i].get_position() - old_positions[i] + accelerations[i] * this->timestep * this->timestep);
        old_positions[i] = current;
    }
}

template class Integrator<2>;
template class Integrator<3>;

template class Euler<2>;
template class Euler<3>;

template class Implicit_Euler<2>;
template class Implicit_Euler<3>;

template class RK2<2>;
template class RK2<3>;

template class Verlet<2>;
template class Verlet<3>;
