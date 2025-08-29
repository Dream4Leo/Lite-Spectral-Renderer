#pragma once

#include <lsr/core/const.h>
#include <lsr/core/ray.h>
#include <lsr/math/point.h>

NAMESPACE_BEGIN

class Bound3f {
public:

  Point3f p_min, p_max;

  Bound3f(): p_min(INF), p_max(-INF) {}

  bool test_intersection(const Ray &ray) {
    
    Float tl = ray.t_min, tr = ray.t_max;
    Vector3f inv_dir = (Float)1.0 / ray.dir;

    for (int i = 0; i < 3; ++i) {
      
      Float tli = (p_min[i] - ray.pos[i]) * inv_dir[i];
      Float tri = (p_max[i] - ray.pos[i]) * inv_dir[i];
      
      if (tli > tri)
        std::swap(tli, tri);
      
      tl = tli > tl ? tli : tl;
      tr = tri < tr ? tri : tr;
      
      if (tl > tr)
        return false;
    }
    return true;
  }

  void add(const Bound3f &b) {
    p_min.x = std::min(p_min.x, b.p_min.x);
    p_min.y = std::min(p_min.y, b.p_min.y);
    p_min.z = std::min(p_min.z, b.p_min.z);
    
    p_max.x = std::max(p_max.x, b.p_max.x);
    p_max.y = std::max(p_max.y, b.p_max.y);
    p_max.z = std::max(p_max.z, b.p_max.z);
  }

  void add(const Point3f &p) {
    p_min.x = std::min(p_min.x, p.x);
    p_min.y = std::min(p_min.y, p.y);
    p_min.z = std::min(p_min.z, p.z);
    
    p_max.x = std::max(p_max.x, p.x);
    p_max.y = std::max(p_max.y, p.y);
    p_max.z = std::max(p_max.z, p.z);
  }

  Float center(int dim) const {
    return (p_min[dim] + p_max[dim]) / 2;
  }

  Point3f center() const {
    return (p_min + p_max) / 2;
  }

  int max_dim() const {
    Vector3f delta = p_max - p_min;
    if (delta.x > delta.y && delta.x > delta.z)
      return 0;
    else if (delta.y > delta.z)
      return 1;
    else
      return 2;
  }
};

NAMESPACE_END