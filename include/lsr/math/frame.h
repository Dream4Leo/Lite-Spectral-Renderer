#pragma once

#include <lsr/math/vector.h>

NAMESPACE_BEGIN

/**
 * \brief
 */
class Frame {
public:

  Vector3f u, v, n;
  
  /**
   * \brief Convert vector from world space to local frame.
   */
  Vector3f to_local(const Vector3f &w) const {
    return Vector3f(u.dot(w), v.dot(w), n.dot(w));
  }

  /**
   * \brief Convert vector from local frame to world space.
   */
  Vector3f to_world(const Vector3f &w) const {
    return u * w.x + v * w.y + n * w.z;
  }

  Frame() {}

  // FUTURE Construct frame based on texture uv gradient
  Frame(const Vector3f &n): v(0, 0, 1), n(n) {
    if (!PARALLEL(n, v)) {
      u = n.cross(v).normalize();
      v = u.cross(n);
    } else {
      u = Vector3f(1, 0, 0);
      v = Vector3f(0, 1, 0);
    }
  }
};

NAMESPACE_END