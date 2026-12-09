#pragma once
#include <iostream>
#include "vec3.hpp"


class Body {
private:
    double mass;
    double force_parameter;
    Vec3 position;
    Vec3 velocity;
public:
    Body();
    Body(double G, double mass, const Vec3& position, const Vec3& velocity);
    void set_position(const Vec3& new_position);
    void set_velocity(const Vec3& new_velocity);

    double get_mass() const;
    double get_force_parameter() const;
    Vec3 get_position() const;
    Vec3 get_velocity() const;

    void add_position(const Vec3& addition_position);
    void add_velocity(const Vec3& addition_velocity);

    friend std::ostream& operator<<(std::ostream& out, const Body& body) {
        out << "Mass: " << body.mass << " Position: " << body.position << "Velocity: " << body.velocity;
        return out;
    }
};


Vec3 get_distance(Body& body1, Body& body2);
Vec3 get_force(Body& body1, Body& body2);
Vec3 get_inv_distance2(const Vec3& position1, const Vec3& position2);
