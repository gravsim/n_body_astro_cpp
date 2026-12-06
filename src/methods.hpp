#pragma once
#include "body.hpp"


template<size_t D>
class Integrator {
protected:
    int bodies_number;
    double timestep;
public:
    Integrator(Body<D>* bodies, int bodies_number, double timestep);
    virtual ~Integrator() = default;
    virtual void make_step(Body<D>* bodies) = 0;
};


template<size_t D>
class Euler: public Integrator<D> {
protected:
    Vec<D>* accelerations;
public:
    Euler(Body<D>* bodies, int bodies_number, double timestep);
    ~Euler() override;
    void make_step(Body<D>* bodies) override;
};


template<size_t D>
class Implicit_Euler: public Integrator<D> {
public:
    Implicit_Euler(Body<D>* bodies, int bodies_number, double timestep);
    void make_step(Body<D>* bodies) override;
};


template<size_t D>
class RK2: public Integrator<D> {
protected:
    Vec<D>* half_velocities;
    Vec<D>* half_positions;
public:
    RK2(Body<D>* bodies, int bodies_number, double timestep);
    ~RK2() override;
    void make_step(Body<D>* bodies) override;
};


template<size_t D>
class Verlet: public Integrator<D> {
protected:
    Vec<D>* old_positions;
    Vec<D>* accelerations;
public:
    Verlet(Body<D>* bodies, int bodies_number, double timestep);
    ~Verlet() override;
    void make_step(Body<D>* bodies) override;
};
