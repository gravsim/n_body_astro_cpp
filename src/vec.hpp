#pragma once
#include <iostream>


bool double_equal(double a, double b);


int int_sign(double a);


template<size_t D>
class Vec
{
private:
    double _x;
    double _y;
    double _z;
public:
    Vec();
    Vec(double x, double y, double z);
    double x() const;
    double y() const;
    double z() const;
    double get_norm() const;
    double get_norm_squared() const;
    void set_x(double x0);
    void set_y(double y0);
    void set_z(double z0);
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

    friend std::istream& operator>>(std::istream& in, Vec<D>& vec) {
        return in >> vec._x >> vec._y;
    }
};


template<size_t D>
Vec<D> operator*(double coefficient, const Vec<D>& vec) {
    return vec * coefficient;
}


template<size_t D>
std::ostream& operator<<(std::ostream& out, const Vec<D>& vec);


template<size_t D>
double cross2(const Vec<D>& a, const Vec<D>& b);


template<size_t D>
double dot(const Vec<D>& a, const Vec<D>& b);


template<size_t D>
double distance(const Vec<D>& a, const Vec<D>& b);


template<size_t D>
int vectors_sign(const Vec<D>& point, const Vec<D>& start, const Vec<D>& end);


template<size_t D>
double cos_between(const Vec<D>& a, const Vec<D>& b);
