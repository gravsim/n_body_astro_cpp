
#include "body.hpp"


Body::Body(): mass(0), force_parameter(0), position(Vec<2>()), velocity(Vec<2>()) {}


Body::Body(double G, double mass, const Vec<2>& position, const Vec<2>& velocity):
    mass(mass),
    force_parameter(G * mass),
    position(position),
    velocity(velocity) {}


void Body::set_position(const Vec<2>& new_position) {
    position = new_position;
}


void Body::set_velocity(const Vec<2>& new_velocity) {
    velocity = new_velocity;
}


double Body::get_mass() const {
    return mass;
}


double Body::get_force_parameter() const {
    return force_parameter;
}


Vec<2> Body::get_position() const {
    return position;
}


Vec<2> Body::get_velocity() const {
    return velocity;
}


void Body::add_position(const Vec<2>& addition_position) {
    position += addition_position;
}


void Body::add_velocity(const Vec<2>& addition_velocity) {
    velocity += addition_velocity;
}


Vec<2> get_distance(Body& body1, Body& body2) {
    return body2.get_position() - body1.get_position();
}


Vec<2> get_force(Body& body1, Body& body2) {
    Vec<2> distance = get_distance(body1, body2);
    return distance.normalized() / distance.get_norm_squared();
}


Vec<2> get_force_pos(const Vec<2>& position1, const Vec<2>& position2) {
    Vec<2> distance = position2 - position1;
    return distance.normalized() / distance.get_norm_squared();
}


std::ostream& operator<<(std::ostream& out, const Body& body) {
    out << "Mass: " << body.mass << " Position: " << body.position << "Velocity: " << body.velocity;
    return out;
}
