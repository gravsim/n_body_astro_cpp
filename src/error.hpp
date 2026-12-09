#pragma once
#include "body.hpp"


class Error: public std::exception {
protected:
    const char* message;
public:
    explicit Error(const char* msg);
    const char* what() const noexcept override;
};


class Config_Error: public Error {
public:
    explicit Config_Error(const char* msg);
    const char* what() const noexcept override;
};


class Calculation_error: public Error {
protected:
    const char* operation;
public:
    Calculation_error(const char* msg, const char* operation);
    const char* what() const noexcept override;
    const char* get_operation() const noexcept;
};
