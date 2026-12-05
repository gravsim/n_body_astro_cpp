#pragma once
#include "body.hpp"


class Integrator {
protected:
    const int bodies_number;
    double timestep;
public:
    Integrator(Body* bodies, int bodies_number, double timestep);
    virtual ~Integrator() = default;
    virtual void make_step(Body* bodies) = 0;
};


class Euler: public Integrator {
protected:
    Vec<2>* accelerations;
public:
    Euler(Body* bodies, int bodies_number, double timestep);
    ~Euler() override;
    void make_step(Body* bodies) override;
};


class Implicit_Euler: public Integrator {
public:
    Implicit_Euler(Body* bodies, int bodies_number, double timestep);
    void make_step(Body* bodies) override;
};


class RK2: public Integrator {
protected:
    Vec<2>* half_velocities;
    Vec<2>* half_positions;
public:
    RK2(Body* bodies, int bodies_number, double timestep);
    ~RK2() override;
    void make_step(Body* bodies) override;
};


class Verlet: public Integrator {
protected:
    Vec<2>* old_positions;
    Vec<2>* accelerations;
public:
    Verlet(Body* bodies, int bodies_number, double timestep);
    ~Verlet() override;
    void make_step(Body* bodies) override;
};
