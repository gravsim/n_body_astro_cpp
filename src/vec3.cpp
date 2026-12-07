#include "vec3.hpp"
#include <cmath>
#include "error.hpp"
#define PRECISION 1e-15



bool double_equal(double a, double b) {
    return fabs(a - b) <= PRECISION;
}


int int_sign(double a) {
    if (a < -PRECISION) {
        return -1;
    }
    if (a > PRECISION) {
        return 1;
    }
    return 0;
}


Vec3::Vec3(): _x(0), _y(0), _z(0) {}


Vec3::Vec3(double x, double y, double z): _x(x), _y(y), _z(z) {}


double Vec3::x() const {
    return _x;
}


double Vec3::y() const {
    return _y;
}


double Vec3::z() const {
    return _z;
}


double Vec3::get_norm() const {
    return sqrt(_x * _x + _y * _y + _z * _z);
}


double Vec3::get_norm_squared() const {
    return _x * _x + _y * _y + _z * _z;
}


void Vec3::set_x(double x0) {
    this->_x = x0;
}


void Vec3::set_y(double y0) {
    this->_y = y0;
}


void Vec3::set_z(double z0) {
    this->_z = z0;
}


Vec3& Vec3::operator=(const Vec3& vec) {
    _x = vec._x;
    _y = vec._y;
    _z = vec._z;
    return *this;
}


Vec3 Vec3::operator+(const Vec3& vec) const {
    return Vec3(_x + vec._x, _y + vec._y, _z + vec._z);
}


Vec3 Vec3::operator-(const Vec3& vec) const {
    return Vec3(_x - vec._x, _y - vec._y, _z - vec._z);
}


Vec3 Vec3::operator-() const {
    return Vec3(-_x, -_y, -_z);
}


Vec3 Vec3::operator*(double coefficient) const {
    return Vec3(_x * coefficient, _y * coefficient, _z * coefficient);
}


Vec3 operator*(double coefficient, const Vec3& vec) {
    return vec * coefficient;
}


Vec3 Vec3::operator/(double coefficient) const {
    if (double_equal(coefficient, 0.0)) {
        throw Calculation_error("Coefficient equals 0", "operator/");
    }
    return Vec3(_x / coefficient, _y / coefficient, _z / coefficient);
}


Vec3& Vec3::operator+=(const Vec3& vec) {
    _x += vec._x;
    _y += vec._y;
    _z += vec._z;
    return *this;
}


Vec3& Vec3::operator-=(const Vec3& vec) {
    _x -= vec._x;
    _y -= vec._y;
    _z -= vec._z;
    return *this;
}


Vec3& Vec3::operator*=(double coefficient) {
    _x *= coefficient;
    _y *= coefficient;
    _z *= coefficient;
    return *this;
}


Vec3& Vec3::operator/=(double coefficient) {
    if (double_equal(coefficient, 0.0)) {
        throw Calculation_error("Coefficient equals 0", "operator/");
    }
    _x /= coefficient;
    _y /= coefficient;
    _z /= coefficient;
    return *this;
}


bool Vec3::operator==(const Vec3& vec) const {
    return double_equal(_x, vec._x) && double_equal(_y, vec._y) && double_equal(_z, vec._z);
}


bool Vec3::operator<=(const Vec3& vec) const {
    if (!double_equal(_x, vec._x)) {
        return _x <= vec._x;
    }
    if (!double_equal(_y, vec._y)) {
        return _y <= vec._y;
    }
    if (!double_equal(_z, vec._z)) {
        return _z <= vec._z;
    }
    return false;
}


bool Vec3::operator>=(const Vec3& vec) const {
    if (!double_equal(_x, vec._x)) {
        return _x >= vec._x;
    }
    if (!double_equal(_y, vec._y)) {
        return _y >= vec._y;
    }
    if (!double_equal(_z, vec._z)) {
        return _z >= vec._z;
    }
    return false;
}


bool Vec3::operator<(const Vec3& vec) const {
    if (!double_equal(_x, vec._x)) {
        return _x < vec._x;
    }
    if (!double_equal(_y, vec._y)) {
        return _y < vec._y;
    }
    if (!double_equal(_z, vec._z)) {
        return _z < vec._z;
    }
    return false;
}


bool Vec3::operator>(const Vec3& vec) const {
    if (!double_equal(_x, vec._x)) {
        return _x > vec._x;
    }
    if (!double_equal(_y, vec._y)) {
        return _y > vec._y;
    }
    if (!double_equal(_z, vec._z)) {
        return _z > vec._z;
    }
    return false;
}


double Vec3::operator[](int coord) const {
    if (coord < 0 || coord > 2) {
        throw Calculation_error("Coordinate index must be 0, 1, or 2", "operator[]");
    }
    switch (coord) {
        case 0:
            return _x;
        case 1:
            return _y;
        case 2:
            return _z;
        default:
            return 0;
    }
}


void Vec3::set_coord(int coord, double value) {
    if (coord < 0 || coord > 2) {
        throw Calculation_error("Coordinate index must be 0, 1, or 2", "set_coord");
    }
    switch (coord) {
        case 0:
            _x = value;
        case 1:
            _y = value;
        case 2:
            _z = value;
        default:
            return;
    }
}


std::ostream& operator<<(std::ostream& out, const Vec3& vec) {
    out << "(" << vec.x() << ", " << vec.y() << ", " << vec.z() << ") ";
    return out;
}


std::istream& operator>>(std::istream& in, Vec3& vec) {
    return in >> vec._x >> vec._y >> vec._z;
}


Vec3 Vec3::normalized() const {
    double norm = this->get_norm();
    if (!double_equal(norm, 0)) {
        return Vec3(_x, _y, _z) / norm;
    }
    return Vec3{0, 0, 0};
}


double distance(const Vec3& a, const Vec3& b) {
    return (a - b).get_norm();
}


double cross2(const Vec3& a, const Vec3& b) {
    return a._x * b._y - a._y * b._x;
}


double dot(const Vec3& a, const Vec3& b) {
    return a._x * b._x + a._y * b._y + a._z * b._z;
}


int vectors_sign(const Vec3& point, const Vec3& start, const Vec3& end) {
    Vec3 edge = end - start;
    Vec3 diff = point - start;
    int result = int_sign(cross2(edge, diff));
    return result;
}


double cos_between(const Vec3& a, const Vec3& b) {
    return dot(a.normalized(), b.normalized());
}
