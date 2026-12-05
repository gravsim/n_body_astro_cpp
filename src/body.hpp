#pragma once
#include <iostream>
#include "vec2.hpp"


class Body {
private:
    double mass;
    double force_parameter;
    Vec<2> position;
    Vec<2> velocity;
public:
    Body();
    Body(double G, double mass, const Vec<2>& position, const Vec<2>& velocity);
    void set_position(const Vec<2>& new_position);
    void set_velocity(const Vec<2>& new_velocity);

    double get_mass() const;
    double get_force_parameter() const;
    Vec<2> get_position() const;
    Vec<2> get_velocity() const;

    void add_position(const Vec<2>& addition_position);
    void add_velocity(const Vec<2>& addition_velocity);

    friend std::ostream& operator<<(std::ostream& out, const Body& body);
};

Vec<2> get_force(Body& body1, Body& body2);
Vec<2> get_force_pos(const Vec<2>& position1, const Vec<2>& position2);
