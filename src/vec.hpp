#pragma once
#include <iostream>

template<size_t D>
class Vec
{
private:
    double coordinates[D];
public:
    Vec();
    Vec(double x, double y);
    double x() const;
    double y() const;
    double z() const;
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
    friend std::ostream& operator<<(std::ostream& out, const Vec& vec);
    friend std::istream& operator>>(std::istream& in, Vec& vec);

    friend double cross2(const Vec& a, const Vec& b);
    friend double dot(const Vec& a, const Vec& b);
    explicit operator double() const;
    explicit operator int() const;
};

template<size_t D>
Vec<D> operator*(double coefficient, const Vec<D>& vec);
