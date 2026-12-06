#include "vec2.hpp"
#include <cmath>



Vec<2>::Vec(): _x(0), _y(0) {
}


Vec<2>::Vec(double x, double y): _x(x), _y(y) {
}


double Vec<2>::x() const {
    return _x;
}


double Vec<2>::y() const {
    return _y;
}


double Vec<2>::get_norm() const {
    return sqrt(_x * _x + _y * _y);
}


double Vec<2>::get_norm_squared() const {
    return _x * _x + _y * _y;
}


void Vec<2>::set_x(double x0) {
    this->_x = x0;
}


void Vec<2>::set_y(double y0) {
    this->_y = y0;
}


Vec<2>& Vec<2>::operator=(const Vec<2>& vec) {
    _x = vec._x;
    _y = vec._y;
    return *this;
}


Vec<2> Vec<2>::operator+(const Vec<2>& vec) const {
    return Vec(_x + vec._x, _y + vec._y);
}


Vec<2> Vec<2>::operator-(const Vec<2>& vec) const {
    return Vec(_x - vec._x, _y - vec._y);
}


Vec<2> Vec<2>::operator-() const {
    return Vec(-_x, -_y);
}


Vec<2> Vec<2>::operator*(double coefficient) const {
    return Vec(_x * coefficient, _y * coefficient);
}


Vec<2> operator*(double coefficient, const Vec<2>& vec) {
    return vec * coefficient;
}


Vec<2> Vec<2>::operator/(double coefficient) const {
    return Vec(_x / coefficient, _y / coefficient);
}


Vec<2>& Vec<2>::operator+=(const Vec& vec) {
    _x += vec._x;
    _y += vec._y;
    return *this;
}


Vec<2>& Vec<2>::operator-=(const Vec& vec) {
    _x -= vec._x;
    _y -= vec._y;
    return *this;
}


Vec<2>& Vec<2>::operator*=(double coefficient) {
    _x *= coefficient;
    _y *= coefficient;
    return *this;
}


Vec<2>& Vec<2>::operator/=(double coefficient) {
    _x /= coefficient;
    _y /= coefficient;
    return *this;
}


bool Vec<2>::operator==(const Vec& vec) const {
    return double_equal(_x, vec._x) && double_equal(_y, vec._y);
}


bool Vec<2>::operator<=(const Vec& vec) const {
    if (!double_equal(_x, vec._x)) {
        return _x <= vec._x;
    }
    if (!double_equal(_y, vec._y)) {
        return _y <= vec._y;
    }
    return false;
}


bool Vec<2>::operator>=(const Vec& vec) const {
    if (!double_equal(_x, vec._x)) {
        return _x >= vec._x;
    }
    if (!double_equal(_y, vec._y)) {
        return _y >= vec._y;
    }
    return false;
}


bool Vec<2>::operator<(const Vec& vec) const {
    if (!double_equal(_x, vec._x)) {
        return _x < vec._x;
    }
    if (!double_equal(_y, vec._y)) {
        return _y < vec._y;
    }
    return false;
}


bool Vec<2>::operator>(const Vec& vec) const {
    if (!double_equal(_x, vec._x)) {
        return _x > vec._x;
    }
    if (!double_equal(_y, vec._y)) {
        return _y > vec._y;
    }
    return false;
}


double Vec<2>::operator[](int coord) const {
    switch (coord) {
        case 0:
            return _x;
        case 1:
            return _y;
        default:
            return 0;
    }
}


void Vec<2>::set_coord(int coord, double value) {
    switch (coord) {
        case 0:
            _x = value;
        case 1:
            _y = value;
        default:
            return;
    }
}


template<>
std::ostream& operator<<(std::ostream& out, const Vec<2>& vec) {
    out << "(" << vec.x() << ", " << vec.y() << ") ";
    return out;
}


std::istream& operator>>(std::istream& in, Vec<2>& vec) {
    return in >> vec._x >> vec._y;
}


Vec<2> Vec<2>::normalized() const {
    return Vec(_x / this->get_norm(), _y / this->get_norm());
}



double distance(const Vec<2>& a, const Vec<2>& b) {
    return (a - b).get_norm();
}


template<>
double cross2(const Vec<2>& a, const Vec<2>& b) {
    return a.x() * b.y() - a.y() * b.x();
}


template<>
double dot(const Vec<2>& a, const Vec<2>& b) {
    return a.x() * b.x() + a.y() * b.y();
}


template<>
int vectors_sign(const Vec<2>& point, const Vec<2>& start, const Vec<2>& end) {
    Vec<2> edge = end - start;
    Vec<2> diff = point - start;
    int result = int_sign(cross2(edge, diff));
    return result;
}


template<>
double cos_between(const Vec<2>& a, const Vec<2>& b) {
    return dot(a.normalized(), b.normalized());
}
