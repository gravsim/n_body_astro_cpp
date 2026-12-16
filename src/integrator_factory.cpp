
#include "integrator_factory.hpp"
#include <filesystem>


template<class T>
Integrator* Concrete_Factory<T>::create_integrator(Parser_compute *parser) const {
    return new T(parser);
}


Integrator_Factory* get_integrator_factory(Parser_compute* parser) {
    if (parser->get_integrator() == "semi_implicit_euler") {
        return new Concrete_Factory<Semi_Implicit_Euler>();
    }
    if (parser->get_integrator() == "rk2") {
        return new Concrete_Factory<RK2>();
    }
    if (parser->get_integrator() == "verlet") {
        return new Concrete_Factory<Verlet>();
    }
    return new Concrete_Factory<Euler>();
}


void Integrator_Factory::run(Parser_compute* parser, double* milliseconds = nullptr) {
    Integrator* integrator = create_integrator(parser);
    if (milliseconds != nullptr) {
        auto t1 = std::chrono::high_resolution_clock::now();
        integrator->simulate();
        auto t2 = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double, std::milli> ms = t2 - t1;
        *milliseconds = ms.count();
    } else {
        integrator->simulate();
    }
}
