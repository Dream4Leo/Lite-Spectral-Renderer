#pragma once

#include <lsr/core/common.h>
#include <lsr/core/bvh.h>
#include <lsr/api/shape.h>
#include <lsr/api/emitter.h>
#include <lsr/api/sampler.h>

#include <vector>

NAMESPACE_BEGIN

/**
 * \brief Scene data structure holding primitives and emitters.
 */
class Scene {
public:

  Discrete *m_emitter_distribution;
  
  BVH *m_accelerator;

  std::vector<Shape*> m_shapes;
  
  // Proxy array of emitters
  std::vector<Emitter*> emitters;
  
  
  Scene(Props props);

  ~Scene();

  /**
   * \brief Intersect the given ray against all primitives in the scene 
   * and return whether an intersection is found to occlude the emission point 
   * indicated by ray.pos + ray.dir * t_max.
   * This function is primarly used for visibility test after emitter sampling.
   */
  bool test_intersection(const Ray &ray) const;

  /**
   * \brief Intersect the given ray against all primitives in the scene
   * and return the intersection information (nullptr if not exists).
   */
  IntersectionPtr compute_intersection(const Ray &ray) const;
  
  /**
   * \brief Sample a ray from one of the scene emitters to a given world position.
   */
  EmitterSamplePtr sample_emitter(const Intersection &its, Sampler *sampler) const;

  /**
   * \brief Evaluate the emission and pdf from emitter intersection 
   * to a given world position.
   */
  EmitterEvalPtr eval_emitter(const Point3f &p, const Intersection &its) const;
};

NAMESPACE_END