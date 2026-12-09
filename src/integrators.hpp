#pragma once
#include "body.hpp"
#include "parser.hpp"


class Integrator {
protected:
    const int bodies_number;
    const double G;
    const double end_time;
    const double write_period;
    double timestep;
    const int steps;
    const int write_steps;
    Body* bodies;
    Parser_compute* parser;
public:
    explicit Integrator(Parser_compute* parser);
    virtual ~Integrator();
    Body* get_bodies() const;
    void set_bodies() const;
    void set_body(int body_index, const Body& body) const;
    void simulate();
    void print_bodies() const;
    virtual void make_step(Body* bodies) = 0;
};


class Euler: public Integrator {
protected:
    Vec3* accelerations;
public:
    explicit Euler(Parser_compute* parser);
    ~Euler() override;
    void make_step(Body* bodies) override;
};


class Implicit_Euler: public Integrator {
public:
    explicit Implicit_Euler(Parser_compute* parser);
    void make_step(Body* bodies) override;
};


class RK2: public Integrator {
protected:
    Vec3* half_velocities;
    Vec3* half_positions;
public:
    explicit RK2(Parser_compute* parser);
    ~RK2() override;
    void make_step(Body* bodies) override;
};


class Verlet: public Integrator {
protected:
    Vec3* old_positions;
    Vec3* accelerations;
public:
    explicit Verlet(Parser_compute* parser);
    ~Verlet() override;
    void make_step(Body* bodies) override;
};
