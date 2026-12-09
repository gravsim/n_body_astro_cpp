
#include "body.hpp"


Body::Body(): mass(0), force_parameter(0), position(Vec3()), velocity(Vec3()) {}


Body::Body(double G, double mass, const Vec3& position, const Vec3& velocity):
    mass(mass),
    force_parameter(G * mass),
    position(position),
    velocity(velocity) {}


void Body::set_position(const Vec3& new_position) {
    position = new_position;
}


void Body::set_velocity(const Vec3& new_velocity) {
    velocity = new_velocity;
}


double Body::get_mass() const {
    return mass;
}


double Body::get_force_parameter() const {
    return force_parameter;
}


Vec3 Body::get_position() const {
    return position;
}


Vec3 Body::get_velocity() const {
    return velocity;
}


void Body::add_position(const Vec3& addition_position) {
    position += addition_position;
}


void Body::add_velocity(const Vec3& addition_velocity) {
    velocity += addition_velocity;
}


Vec3 get_distance(Body& body1, Body& body2) {
    return body2.get_position() - body1.get_position();
}


Vec3 get_force(Body& body1, Body& body2) {
    Vec3 distance = get_distance(body1, body2);
    return distance.normalized() / distance.get_norm_squared();
}


Vec3 get_inv_distance2(const Vec3& position1, const Vec3& position2) {
    Vec3 distance = position2 - position1;
    return distance.normalized() / distance.get_norm_squared();
}
