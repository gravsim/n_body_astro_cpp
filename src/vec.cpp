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
Vec<D>::Vec(): _x(0), _y(0) {
}


template<size_t D>
Vec<D>::Vec(double x, double y): _x(x), _y(y) {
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
Vec<D>& Vec<D>::operator=(const Vec& vec) {
    _x = vec._x;
    _y = vec._y;
    return *this;
}


template<size_t D>
Vec<D> Vec<D>::operator+(const Vec& vec) const {
    return Vec(_x + vec._x, _y + vec._y);
}


template<size_t D>
Vec<D> Vec<D>::operator-(const Vec& vec) const {
    return Vec(_x - vec._x, _y - vec._y);
}


template<size_t D>
Vec<D> Vec<D>::operator-() const {
    return Vec(-_x, -_y);
}


template<size_t D>
Vec<D> Vec<D>::operator*(double coefficient) const {
    return Vec(_x * coefficient, _y * coefficient);
}


template<size_t D>
Vec<D> operator*(double coefficient, const Vec<D>& vec) {
    return vec * coefficient;
}


template<size_t D>
Vec<D> Vec<D>::operator/(double coefficient) const {
    return Vec(_x / coefficient, _y / coefficient);
}


template<size_t D>
Vec<D>& Vec<D>::operator+=(const Vec& vec) {
    _x += vec._x;
    _y += vec._y;
    return *this;
}


template<size_t D>
Vec<D>& Vec<D>::operator-=(const Vec& vec) {
    _x -= vec._x;
    _y -= vec._y;
    return *this;
}


template<size_t D>
Vec<D>& Vec<D>::operator*=(double coefficient) {
    _x *= coefficient;
    _y *= coefficient;
    return *this;
}


template<size_t D>
Vec<D>& Vec<D>::operator/=(double coefficient) {
    _x /= coefficient;
    _y /= coefficient;
    return *this;
}


template<size_t D>
bool Vec<D>::operator==(const Vec& vec) const {
    return double_equal(_x, vec._x) && double_equal(_y, vec._y);
}


template<size_t D>
bool Vec<D>::operator<=(const Vec& vec) const {
    if (!double_equal(_x, vec._x)) {
        return _x <= vec._x;
    }
    if (!double_equal(_y, vec._y)) {
        return _y <= vec._y;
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
    return false;
}


template<size_t D>
Vec<D>::operator double() const {
    return get_norm();
}


template<size_t D>
Vec<D>::operator int() const {
    return (int)get_norm();
}


template<size_t D>
std::ostream& operator<<(std::ostream& out, const Vec<D>& vec) {
    out << "(" << vec._x << ", " << vec._y << ") ";
    return out;
}


template<size_t D>
std::istream& operator>>(std::istream& in, Vec<D>& vec) {
    return in >> vec._x >> vec._y;
}


template<size_t D>
Vec<D> Vec<D>::normalized() const {
    return Vec(_x / this->get_norm(), _y / this->get_norm());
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
