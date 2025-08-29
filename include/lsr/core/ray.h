#pragma once

#include <lsr/math/vector.h>
#include <lsr/math/point.h>

NAMESPACE_BEGIN

/**
 * \brief Ray structure recording origin and direction.
 */ 
class Ray {
public:

  Ray(const Point3f &pos, const Vector3f &dir, Float t_max = INF, Float t_min = ITS_DELTA)
    : pos(pos), t_max(t_max), dir(dir.normalize()), t_min(t_min) {}

  Ray(const Point3f &pos, const Point3f &target, Float t_max = INF, Float t_min = ITS_DELTA)
    : pos(pos), t_max(t_max), dir((target-pos).normalize()), t_min(t_min) {}

  Point3f pos;
  Float t_max;
  Vector3f dir;
  Float t_min;

};

NAMESPACE_END