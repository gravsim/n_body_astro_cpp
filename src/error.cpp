#pragma once
#include "error.hpp"


Error::Error(const char* msg): message(msg) {}


const char *Error::what() const noexcept {
    return message;
}


Config_Error::Config_Error(const char* msg): Error(msg) {

}


const char *Config_Error::what() const noexcept {
    return message;
}


Calculation_error::Calculation_error(const char* msg, const char* operation): Error(msg) {
    this->operation = operation;
}


const char *Calculation_error::what() const noexcept {
    return message;
}


const char *Calculation_error::get_operation() const noexcept {
    return operation;
}
