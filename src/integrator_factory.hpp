#pragma once
#include "parser.hpp"
#include "integrators.hpp"

class Integrator_Factory {

public:
    virtual ~Integrator_Factory() = default;
    virtual Integrator* create_integrator(Parser_compute* parser) const = 0;
    void run(Parser_compute* parser, double* milliseconds);
};

template <class T>
class Concrete_Factory: public Integrator_Factory {
public:
    Integrator* create_integrator(Parser_compute* parser) const override;
};

Integrator_Factory* get_integrator_factory(Parser_compute* parser);
