#pragma once
#include <iostream>


bool double_equal(double a, double b);


int int_sign(double a);


class Vec3
{
private:
    double _x;
    double _y;
    double _z;
public:
    Vec3();
    Vec3(double x, double y, double z);
    Vec3(double* array);
    double x() const;
    double y() const;
    double z() const;
    double get_norm() const;
    double get_norm_squared() const;
    void set_x(double x0);
    void set_y(double y0);
    void set_z(double z0);
    Vec3 normalized() const;

    Vec3& operator=(const Vec3& vec);
    Vec3 operator+(const Vec3& vec) const;
    Vec3 operator-(const Vec3& vec) const;
    Vec3 operator-() const;
    Vec3 operator*(double coefficient) const;
    Vec3 operator/(double coefficient) const;

    Vec3& operator+=(const Vec3& vec);
    Vec3& operator-=(const Vec3& vec);
    Vec3& operator*=(double coefficient);
    Vec3& operator/=(double coefficient);
    bool operator==(const Vec3& vec) const;
    bool operator<=(const Vec3& vec) const;
    bool operator>=(const Vec3& vec) const;
    bool operator<(const Vec3& vec) const;
    bool operator>(const Vec3& vec) const;
    double operator[](int coord) const;
    void set_coord(int coord, double value);

    friend std::ostream& operator<<(std::ostream& out, const Vec3& vec);
    friend std::istream& operator>>(std::istream& in, Vec3& vec);
    friend double cross2(const Vec3& a, const Vec3& b);
    friend double dot(const Vec3& a, const Vec3& b);
    friend double distance(const Vec3& a, const Vec3& b);
    friend int vectors_sign(const Vec3& point, const Vec3& start, const Vec3& end);
    friend double cos_between(const Vec3& a, const Vec3& b);
};


Vec3 operator*(double coefficient, const Vec3& vec);
