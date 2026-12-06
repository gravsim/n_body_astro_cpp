
#include "body.hpp"

template<size_t D>
Body<D>::Body(): mass(0), force_parameter(0), position(Vec<D>()), velocity(Vec<D>()) {}


template<size_t D>
Body<D>::Body(double G, double mass, const Vec<D>& position, const Vec<D>& velocity):
    mass(mass),
    force_parameter(G * mass),
    position(position),
    velocity(velocity) {}


template<size_t D>
void Body<D>::set_position(const Vec<D>& new_position) {
    position = new_position;
}


template<size_t D>
void Body<D>::set_velocity(const Vec<D>& new_velocity) {
    velocity = new_velocity;
}


template<size_t D>
double Body<D>::get_mass() const {
    return mass;
}


template<size_t D>
double Body<D>::get_force_parameter() const {
    return force_parameter;
}


template<size_t D>
Vec<D> Body<D>::get_position() const {
    return position;
}


template<size_t D>
Vec<D> Body<D>::get_velocity() const {
    return velocity;
}


template<size_t D>
void Body<D>::add_position(const Vec<D>& addition_position) {
    position += addition_position;
}


template<size_t D>
void Body<D>::add_velocity(const Vec<D>& addition_velocity) {
    velocity += addition_velocity;
}


template<size_t D>
Vec<D> get_distance(Body<D>& body1, Body<D>& body2) {
    return body2.get_position() - body1.get_position();
}


template<size_t D>
Vec<D> get_force(Body<D>& body1, Body<D>& body2) {
    Vec<D> distance = get_distance(body1, body2);
    return distance.normalized() / distance.get_norm_squared();
}


template<size_t D>
Vec<D> get_force_pos(const Vec<D>& position1, const Vec<D>& position2) {
    Vec<D> distance = position2 - position1;
    return distance.normalized() / distance.get_norm_squared();
}


template class Body<2>;
template class Body<3>;

template Vec<2> get_distance(Body<2>& body1, Body<2>& body2);
template Vec<3> get_distance(Body<3>& body1, Body<3>& body2);

template Vec<2> get_force(Body<2>& body1, Body<2>& body2);
template Vec<3> get_force(Body<3>& body1, Body<3>& body2);

template Vec<2> get_force_pos(const Vec<2>& position1, const Vec<2>& position2);
template Vec<3> get_force_pos(const Vec<3>& position1, const Vec<3>& position2);
