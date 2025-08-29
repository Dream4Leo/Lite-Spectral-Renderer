#pragma once

#include <cmath>
#include <cassert>

#include <lsr/core/type.h>
#include <pugixml/pugixml.hpp>

NAMESPACE_BEGIN


template <typename T>
class Scalar2 {
public:
  T x, y;
  Scalar2(): x(0), y(0) {}
  Scalar2(T c): x(c), y(c) {
    assert(!std::isnan(c));
  }
  Scalar2(T x, T y): x(x), y(y) {
    assert(!(std::isnan(x) || std::isnan(y)));
  }
  Scalar2(Props props)
    : x(props.attribute("x").as_Float()), // FUTURE revert to 'as_##T()'
      y(props.attribute("y").as_Float()) {
    assert(!(std::isnan(x) || std::isnan(y)));
  }
};

typedef Scalar2<int> Scalar2i;
typedef Scalar2<Float> Scalar2f;


template <typename T>
class Scalar3 {
public:
  T x, y, z;
  Scalar3(): x(0), y(0), z(0) {}
  Scalar3(T c): x(c), y(c), z(c) {
    assert(!std::isnan(c));
  }
  Scalar3(T x, T y, T z): x(x), y(y), z(z) {
    assert(!(std::isnan(x) || std::isnan(y) || std::isnan(z)));
  }
  Scalar3(Props props)
    : x(props.attribute("x").as_Float()), 
      y(props.attribute("y").as_Float()),
      z(props.attribute("z").as_Float()) {
    assert(!(std::isnan(x) || std::isnan(y) || std::isnan(z)));
  }
};

typedef Scalar3<int> Scalar3i;
typedef Scalar3<Float> Scalar3f;



/**
 * \brief 2D vector data
 */
template <typename T>
class Vector2 {
public:

  T x, y, z;

  Vector2(): x(0), y(0) {}
  Vector2(T c): x(c), y(c) {
    assert(!std::isnan(c));
  }
  Vector2(T x, T y): x(x), y(y) {
    assert(!(std::isnan(x) || std::isnan(y)));
  }
  Vector2(const Scalar2<T> s): x(s.x), y(s.y) {}
  Vector2(const T *v): x(v[0]), y(v[1]) {
    assert(!(std::isnan(x) || std::isnan(y)));
  }
  Vector2(Props props)
    : x(props.attribute("x").as_Float()), 
      y(props.attribute("y").as_Float()) {
    assert(!(std::isnan(x) || std::isnan(y)));
  }

  T operator[](int i) const {
    // assert(i >= 0 && i <= 1);
    return (&x)[i];
  }
  Vector2 operator-() const {
    return Vector2(-x, -y);
  }
  
  Vector2 operator+(const Vector2 &v) const {
    return Vector2(x + v.x, y + v.y);
  }
  Vector2& operator+=(const Vector2 &v) {
    x += v.x;
    y += v.y;
    return *this;
  }
  Vector2 operator-(const Vector2 &v) const {
    return Vector2(x - v.x, y - v.y);
  }
  Vector2& operator-=(const Vector2 &v) {
    x -= v.x;
    y -= v.y;
    return *this;
  }
  Vector2 operator*(T c) const {
    assert(!std::isnan(c));
    return Vector2(x * c, y * c);
  }
  Vector2& operator*=(T c) {
    assert(!std::isnan(c));
    x *= c;
    y *= c;
    return *this;
  }
  Vector2 operator/(T c) const {
    assert(c != 0.);
    T c_inv = 1. / c;
    return Vector2(x * c_inv, y * c_inv);
  }
  Vector2& operator/=(T c) {
    assert(c != 0.);
    T c_inv = 1. / c;
    x *= c_inv;
    y *= c_inv;
    return *this;
  }

  bool operator==(const Vector2 &v) const {
    return x == v.x && y == v.y;
  }
  bool operator!=(const Vector2 &v) const {
    return x != v.x || y != v.y;
  }

  T len_sqr() const {
    return x * x + y * y;
  }

  T len() const {
    return sqrt(len_sqr());
  }

  Vector2 normalize() const {
    T l = len();
    // assert(l != 0.);
    return *this / l;
  }

  T dot(const Vector2 &v) const {
    return x * v.x + y * v.y;
  }
};

template <typename T> 
inline Vector2<T> operator*(T c, const Vector2<T> &v) {
  return v * c;
}
template <typename T> 
inline Vector2<T> operator/(T c, const Vector2<T> &v) {
  return Vector2<T>(c / v.x, c / v.y);
}

typedef Vector2<Float> Vector2f;
typedef Vector2<int> Vector2i;


/**
 * \brief 3D vector data
 */
template <typename T>
class Vector3 {
public:

  T x, y, z;

  Vector3(): x(0), y(0), z(0) {}
  Vector3(T c): x(c), y(c), z(c) {
    assert(!std::isnan(c));
  }
  Vector3(T x, T y, T z): x(x), y(y), z(z) {
    assert(!(std::isnan(x) || std::isnan(y) || std::isnan(z)));
  }
  Vector3(const Scalar3<T> s): x(s.x), y(s.y), z(s.z) {}
  Vector3(const T *v): x(v[0]), y(v[1]), z(v[2]) {
    assert(!(std::isnan(x) || std::isnan(y) || std::isnan(z)));
  }
  Vector3(Props props)
    : x(props.attribute("x").as_Float()), 
      y(props.attribute("y").as_Float()),
      z(props.attribute("z").as_Float()) {
    assert(!(std::isnan(x) || std::isnan(y) || std::isnan(z)));
  }

  T operator[](int i) const {
    // assert(i >= 0 && i <= 2);
    return (&x)[i];
  }
  Vector3 operator-() const {
    return Vector3(-x, -y, -z);
  }
  
  Vector3 operator+(const Vector3 &v) const {
    return Vector3(x + v.x, y + v.y, z + v.z);
  }
  Vector3& operator+=(const Vector3 &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  Vector3 operator-(const Vector3 &v) const {
    return Vector3(x - v.x, y - v.y, z - v.z);
  }
  Vector3& operator-=(const Vector3 &v) {
    x -= v.x;
    y -= v.y;
    z -= v.z;
    return *this;
  }
  Vector3 operator*(T c) const {
    assert(!std::isnan(c));
    return Vector3(x * c, y * c, z * c);
  }
  Vector3& operator*=(T c) {
    assert(!std::isnan(c));
    x *= c;
    y *= c;
    z *= c;
    return *this;
  }
  Vector3 operator/(T c) const {
    assert(c != 0.);
    T c_inv = 1. / c;
    return Vector3(x * c_inv, y * c_inv, z * c_inv);
  }
  Vector3& operator/=(T c) {
    assert(c != 0.);
    T c_inv = 1. / c;
    x *= c_inv;
    y *= c_inv;
    z *= c_inv;
    return *this;
  }

  bool operator==(const Vector3 &v) const {
    return x == v.x && y == v.y && z == v.z;
  }
  bool operator!=(const Vector3 &v) const {
    return x != v.x || y != v.y || z != v.z;
  }

  T len_sqr() const {
    return x * x + y * y + z * z;
  }

  T len() const {
    return sqrt(len_sqr());
  }

  Vector3 normalize() const {
    T l = len();
    // assert(l != 0.);
    return *this / l;
  }

  T dot(const Vector3 &v) const {
    return x * v.x + y * v.y + z * v.z;
  }

  Vector3 cross(const Vector3 &v) const {
    return Vector3<T>(
      y * v.z - z * v.y,
      z * v.x - x * v.z,
      x * v.y - y * v.x
    );
  }
};

template <typename T> 
inline Vector3<T> operator*(T c, const Vector3<T> &v) {
  return v * c;
}
template <typename T> 
inline Vector3<T> operator/(T c, const Vector3<T> &v) {
  return Vector3<T>(c / v.x, c / v.y, c / v.z);
}

typedef Vector3<Float> Vector3f;
typedef Vector3<int> Vector3i;

NAMESPACE_END

#define PARALLEL(a, b) (abs((a).normalize().dot((b).normalize())) > 1 - ITS_EPS)