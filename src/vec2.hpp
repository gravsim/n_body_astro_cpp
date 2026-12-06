#pragma once
#include <iostream>
#include "vec.hpp"


template<>
class Vec<2>
{
private:
    double _x;
    double _y;
public:
    Vec();
    Vec(double x, double y);
    double x() const;
    double y() const;
    double get_norm() const;
    double get_norm_squared() const;
    void set_x(double x0);
    void set_y(double y0);
    Vec normalized() const;

    Vec& operator=(const Vec& vec);
    Vec operator+(const Vec& vec) const;
    Vec operator-(const Vec& vec) const;
    Vec operator-() const;
    Vec operator*(double coefficient) const;
    Vec operator/(double coefficient) const;

    Vec& operator+=(const Vec& vec);
    Vec& operator-=(const Vec& vec);
    Vec& operator*=(double coefficient);
    Vec& operator/=(double coefficient);
    bool operator==(const Vec& vec) const;
    bool operator<=(const Vec& vec) const;
    bool operator>=(const Vec& vec) const;
    bool operator<(const Vec& vec) const;
    bool operator>(const Vec& vec) const;
    double operator[](int coord) const;
    void set_coord(int coord, double value);

    friend std::istream& operator>>(std::istream& in, Vec& vec);
};


template<>
inline Vec<2> operator*(double coefficient, const Vec<2>& vec) {
    return vec * coefficient;
}


template<>
std::ostream& operator<<(std::ostream& out, const Vec<2>& vec);



template<>
double cross2(const Vec<2>& a, const Vec<2>& b);


template<>
double dot(const Vec<2>& a, const Vec<2>& b);

template<>
int vectors_sign(const Vec<2>& point, const Vec<2>& start, const Vec<2>& end);

