#pragma once
#include "body.hpp"
#include "parser.hpp"


class Integrator_Factory {

public:
    explicit creat_integrator(Parser_compute* parser);

};


class Euler_Factory: public Integrator_Factory {
protected:
    Vec3* accelerations;
public:
    explicit Euler(Parser_compute* parser);
    ~Euler() override;
    void make_step() override;
};


class Semi_Implicit_Euler: public Integrator {
public:
    explicit Semi_Implicit_Euler(Parser_compute* parser);
    void make_step() override;
};


class RK2: public Integrator {
protected:
    Vec3* half_velocities;
    Vec3* half_positions;
public:
    explicit RK2(Parser_compute* parser);
    ~RK2() override;
    void make_step() override;
};


class Verlet: public Integrator {
protected:
    Vec3* old_positions;
    Vec3* accelerations;
public:
    explicit Verlet(Parser_compute* parser);
    ~Verlet() override;
    void make_step() override;
};
