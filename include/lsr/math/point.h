#pragma once

#include <lsr/core/type.h>
#include <lsr/math/vector.h>

NAMESPACE_BEGIN

/**
 * \brief 2D point data
 */
template <typename T>
class Point2 {
public:
  
  T x, y;

  Point2(): x(0), y(0) {}
  Point2(T c): x(c), y(c) {
    assert(!std::isnan(c));
  }
  Point2(T x, T y): x(x), y(y) {
    assert(!(std::isnan(x) || std::isnan(y)));
  }
  Point2(const Scalar2<T> s): x(s.x), y(s.y) {}
  Point2(const T *v): x(v[0]), y(v[1]) {
    assert(!(std::isnan(x) || std::isnan(y)));
  }
  Point2(Props props)
    : x(props.attribute("x").as_Float()), 
      y(props.attribute("y").as_Float()) {
    assert(!(std::isnan(x) || std::isnan(y)));
  }
  
  T operator[](int i) const {
    // assert(i >= 0 && i <= 1);
    return (&x)[i];
  }
  Point2 operator-() {
    return Point2(-x, -y);
  }

  Point2 operator+(T c) const {
    return Point2(x + c, y + c);
  }
  Point2 operator+(const Scalar2<T> &s) const {
    return Point2(x + s.x, y + s.y);
  }
  Point2 operator+(const Point2<T> &p) const {
    return Point2(x + p.x, y + p.y);
  }
  Point2 operator+(const Vector2<T> &v) const {
    return Point2(x + v.x, y + v.y);
  }
  Point2& operator+=(const Vector2<T> &v) {
    x += v.x;
    y += v.y;
    return *this;
  }

  Point2 operator-(T c) const {
    return Point2(x - c, y - c);
  }
  Vector2<T> operator-(const Point2 &p) const {
    return Vector2<T>(x - p.x, y - p.y);
  }
  Point2 operator-(const Vector2<T> &v) const {
    return Point2(x - v.x, y - v.y);
  }
  Point2& operator-=(const Vector2<T> &v) {
    x -= v.x;
    y -= v.y;
    return *this;
  }

  Point2 operator*(T c) const {
    assert(!std::isnan(c));
    return Point2(x * c, y * c);
  }
  Point2& operator*=(T c) {
    assert(!std::isnan(c));
    x *= c;
    y *= c;
    return *this;
  }
  Point2 operator*(Scalar2<T> s) const {
    return Point2(x * s.x, y * s.y);
  }
  Point2& operator*=(Scalar2<T> s) {
    x *= s.x;
    y *= s.y;
    return *this;
  }

  Point2 operator/(T c) const {
    assert(c != 0.);
    T c_inv = 1. / c;
    return Point2(x * c_inv, y * c_inv);
  }
  Point2& operator/=(T c) {
    assert(c != 0.);
    T c_inv = 1. / c;
    x *= c_inv;
    y *= c_inv;
    return *this;
  }
  Point2 operator/(Scalar2<T> s) const {
    return Point2(x / s.x, y / s.y);
  }
  Point2& operator/=(Scalar2<T> s) {
    x /= s.x;
    y /= s.y;
    return *this;
  }

  bool operator==(const Point2 &p) const {
    return x == p.x && y == p.y;
  }
  bool operator!=(const Point2 &p) const {
    return x != p.x || y != p.y;
  }

  T dist_sqr(const Point2 &p) const {
    return (*this - p).len_sqr();
  }

  T dist(const Point2 &p) const {
    return (*this - p).len();
  }

};

template <typename T> 
inline Point2<T> operator*(T c, const Point2<T> &v) {
  return v * c;
}

typedef Point2<Float> Point2f;
typedef Point2<int> Point2i;


/**
 * \brief 3D point data
 */
template <typename T>
class Point3 {
public:
  
  T x, y, z;

  Point3(): x(0), y(0), z(0) {}
  Point3(T c): x(c), y(c), z(c) {
    assert(!std::isnan(c));
  }
  Point3(T x, T y, T z): x(x), y(y), z(z) {
    assert(!(std::isnan(x) || std::isnan(y) || std::isnan(z)));
  }
  Point3(const Scalar3<T> s): x(s.x), y(s.y), z(s.z) {}
  Point3(const T *v): x(v[0]), y(v[1]), z(v[2]) {
    assert(!(std::isnan(x) || std::isnan(y) || std::isnan(z)));
  }
  Point3(Props props)
    : x(props.attribute("x").as_Float()), 
      y(props.attribute("y").as_Float()),
      z(props.attribute("z").as_Float()) {
    assert(!(std::isnan(x) || std::isnan(y) || std::isnan(z)));
  }

  T operator[](int i) const {
    // assert(i >= 0 && i <= 2);
    return (&x)[i];
  }
  Point3 operator-() {
    return Point3(-x, -y, -z);
  }

  Point3 operator+(T c) const {
    return Point3(x + c, y + c, z + c);
  }
  Point3 operator+(const Scalar3<T> &s) const {
    return Point3(x + s.x, y + s.y, z + s.z);
  }
  Point3 operator+(const Point3<T> &p) const {
    return Point3(x + p.x, y + p.y, z + p.z);
  }
  Point3 operator+(const Vector3<T> &v) const {
    return Point3(x + v.x, y + v.y, z + v.z);
  }
  Point3& operator+=(const Vector3<T> &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }

  Point3 operator-(T c) const {
    return Point3(x - c, y - c, z - c);
  }
  Vector3<T> operator-(const Point3 &p) const {
    return Vector3<T>(x - p.x, y - p.y, z - p.z);
  }
  Point3 operator-(const Vector3<T> &v) const {
    return Point3(x - v.x, y - v.y, z - v.z);
  }
  Point3& operator-=(const Vector3<T> &v) {
    x -= v.x;
    y -= v.y;
    z -= v.z;
    return *this;
  }

  Point3 operator*(T c) const {
    assert(!std::isnan(c));
    return Point3(x * c, y * c, z * c);
  }
  Point3& operator*=(T c) {
    assert(!std::isnan(c));
    x *= c;
    y *= c;
    z *= c;
    return *this;
  }
  Point3 operator*(Scalar3<T> s) const {
    return Point3(x * s.x, y * s.y, z * s.z);
  }
  Point3& operator*=(Scalar3<T> s) {
    x *= s.x;
    y *= s.y;
    z *= s.z;
    return *this;
  }

  Point3 operator/(T c) const {
    assert(c != 0.);
    T c_inv = 1. / c;
    return Point3(x * c_inv, y * c_inv, z * c_inv);
  }
  Point3& operator/=(T c) {
    assert(c != 0.);
    T c_inv = 1. / c;
    x *= c_inv;
    y *= c_inv;
    z *= c_inv;
    return *this;
  }
  Point3 operator/(Scalar3<T> s) const {
    return Point3(x / s.x, y / s.y, z / s.z);
  }
  Point3& operator/=(Scalar3<T> s) {
    x /= s.x;
    y /= s.y;
    z /= s.z;
    return *this;
  }

  bool operator==(const Point3 &p) const {
    return x == p.x && y == p.y && z == p.z;
  }
  bool operator!=(const Point3 &p) const {
    return x != p.x || y != p.y || z != p.z;
  }

  T dist_sqr(const Point3 &p) const {
    return (*this - p).len_sqr();
  }

  T dist(const Point3 &p) const {
    return (*this - p).len();
  }

};

template <typename T> 
inline Point3<T> operator*(T c, const Point3<T> &v) {
  return v * c;
}

typedef Point3<Float> Point3f;
typedef Point3<int> Point3i;

NAMESPACE_END