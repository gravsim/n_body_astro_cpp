#pragma once
#include <iostream>
#include "vec2.hpp"

template<size_t D>
class Body {
private:
    double mass;
    double force_parameter;
    Vec<D> position;
    Vec<D> velocity;
public:
    Body();
    Body(double G, double mass, const Vec<D>& position, const Vec<D>& velocity);
    void set_position(const Vec<D>& new_position);
    void set_velocity(const Vec<D>& new_velocity);

    double get_mass() const;
    double get_force_parameter() const;
    Vec<D> get_position() const;
    Vec<D> get_velocity() const;

    void add_position(const Vec<D>& addition_position);
    void add_velocity(const Vec<D>& addition_velocity);

    friend std::ostream& operator<<(std::ostream& out, const Body& body) {
        out << "Mass: " << body.mass << " Position: " << body.position << "Velocity: " << body.velocity;
        return out;
    }
};


template<size_t D>
Vec<D> get_distance(Body<D>& body1, Body<D>& body2);


template<size_t D>
Vec<D> get_force(Body<D>& body1, Body<D>& body2);


template<size_t D>
Vec<D> get_force_pos(const Vec<D>& position1, const Vec<D>& position2);
