#include "vec.hpp"
#include <cmath>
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


template<size_t D>
Vec<D>::Vec(): _x(0), _y(0), _z(0){
}


template<size_t D>
Vec<D>::Vec(double x, double y, double z): _x(x), _y(y), _z(z){
}


template<size_t D>
double Vec<D>::x() const {
    return _x;
}


template<size_t D>
double Vec<D>::y() const {
    return _y;
}


template<size_t D>
double Vec<D>::z() const {
    return _z;
}


template<size_t D>
double Vec<D>::get_norm() const {
    return sqrt(_x * _x + _y * _y);
}


template<size_t D>
double Vec<D>::get_norm_squared() const {
    return _x * _x + _y * _y;
}


template<size_t D>
void Vec<D>::set_x(double x0) {
    this->_x = x0;
}


template<size_t D>
void Vec<D>::set_y(double y0) {
    this->_y = y0;
}


template<size_t D>
void Vec<D>::set_z(double z0) {
    this->_z = z0;
}



template<size_t D>
Vec<D>& Vec<D>::operator=(const Vec& vec) {
    _x = vec._x;
    _y = vec._y;
    _z = vec._y;
    return *this;
}


template<size_t D>
Vec<D> Vec<D>::operator+(const Vec& vec) const {
    return Vec(_x + vec._x, _y + vec._y, _z + vec._z);
}


template<size_t D>
Vec<D> Vec<D>::operator-(const Vec& vec) const {
    return Vec(_x - vec._x, _y - vec._y, _z - vec._z);
}


template<size_t D>
Vec<D> Vec<D>::operator-() const {
    return Vec<D>(-_x, -_y, -_z);
}


template<size_t D>
Vec<D> Vec<D>::operator*(double coefficient) const {
    return Vec(_x * coefficient, _y * coefficient, _z * coefficient);
}


template<size_t D>
Vec<D> Vec<D>::operator/(double coefficient) const {
    return Vec(_x / coefficient, _y / coefficient, _z / coefficient);
}


template<size_t D>
Vec<D>& Vec<D>::operator+=(const Vec& vec) {
    _x += vec._x;
    _y += vec._y;
    _z += vec._z;
    return *this;
}


template<size_t D>
Vec<D>& Vec<D>::operator-=(const Vec& vec) {
    _x -= vec._x;
    _y -= vec._y;
    _z -= vec._z;
    return *this;
}


template<size_t D>
Vec<D>& Vec<D>::operator*=(double coefficient) {
    _x *= coefficient;
    _y *= coefficient;
    _z *= coefficient;
    return *this;
}


template<size_t D>
Vec<D>& Vec<D>::operator/=(double coefficient) {
    _x /= coefficient;
    _y /= coefficient;
    _z /= coefficient;
    return *this;
}


template<size_t D>
bool Vec<D>::operator==(const Vec& vec) const {
    return double_equal(_x, vec._x) && double_equal(_y, vec._y) && double_equal(_z, vec._z);
}


template<size_t D>
bool Vec<D>::operator<=(const Vec& vec) const {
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


template<size_t D>
bool Vec<D>::operator>=(const Vec& vec) const {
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


template<size_t D>
bool Vec<D>::operator<(const Vec& vec) const {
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


template<size_t D>
bool Vec<D>::operator>(const Vec& vec) const {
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


template<size_t D>
double Vec<D>::operator[](int coord) const {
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


template<size_t D>
void Vec<D>::set_coord(int coord, double value) {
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


template<size_t D>
std::ostream& operator<<(std::ostream& out, const Vec<D>& vec) {
    out << "(" << vec.x() << ", " << vec.y() << ", " << vec.z() << ") ";
    return out;
}


template<size_t D>
Vec<D> Vec<D>::normalized() const {
    return Vec(_x / this->get_norm(), _y / this->get_norm(), _z / this->get_norm());
}


template<size_t D>
double distance(const Vec<D>& a, const Vec<D>& b) {
    return (a - b).get_norm();
}


template<size_t D>
double cross2(const Vec<D>& a, const Vec<D>& b) {
    return a._x * b._y - a._y * b._x;
}


template<size_t D>
double dot(const Vec<D>& a, const Vec<D>& b) {
    return a._x * b._x + a._y * b._y;
}


template<size_t D>
int vectors_sign(const Vec<D>& point, const Vec<D>& start, const Vec<D>& end) {
    Vec edge = end - start;
    Vec diff = point - start;
    int result = int_sign(cross2(edge, diff));
    return result;
}


template<size_t D>
double cos_between(const Vec<D>& a, const Vec<D>& b) {
    return dot(a.normalized(), b.normalized());
}


template class Vec<3>;


template std::ostream& operator<< <3>(std::ostream&, const Vec<3>&);