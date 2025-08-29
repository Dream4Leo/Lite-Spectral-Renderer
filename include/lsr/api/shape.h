#pragma once

#include <lsr/core/common.h>
#include <lsr/api/bsdf.h>
#include <lsr/api/emitter.h>

NAMESPACE_BEGIN

class Shape;
/**
 * \brief Records information of intersection point where ray hits a shape.
 */
class Intersection {
public:

  // The intersected shape
  const Shape *shape;
  
  //
  const Emitter *emitter;
  
  //
  const BSDF *bsdf;

  // World space coord of ray-surface intersection
  Point3f pos;

  // Local frame of normal space
  Frame frame;
  
  // Texture coord
  Point2f uv;


  bool is_emitter() const {
    return emitter != nullptr;
  }

  BSDFSamplePtr sample_bsdf(Scalar2f u, const Vector3f &wo) const {
    
    auto bsdf_sample = bsdf->sample(u, frame.to_local(wo), uv);
    
    if (bsdf_sample == nullptr)
      return nullptr;
    
    bsdf_sample->dir = frame.to_world(bsdf_sample->dir);
    return bsdf_sample;
  }

  BSDFEvalPtr eval_bsdf(const Vector3f &wi, const Vector3f &wo) const {
    return bsdf->eval(frame.to_local(wi), frame.to_local(wo), uv);
  }

  Intersection(const Shape *shape, const Emitter *emitter, const BSDF *bsdf, 
    const Point3f &pos, const Vector3f &normal, const Point2f &uv)
    : shape(shape), emitter(emitter), bsdf(bsdf), pos(pos), frame(normal), uv(uv) {}
};

typedef std::shared_ptr<Intersection> IntersectionPtr;

typedef std::tuple<Point3f, Vector3f, Point2f, Float> ShapeSample;

/**
 * \brief Abstract base class for all primitives.
 */
class Shape {
public:

  // Shared material among shapes (e.g. mesh triangles)
  std::shared_ptr<BSDF> bsdf;

  // The emitter associated to and owned by shape instance
  Emitter *m_emitter;

  // (Axis-aligned) Bounding box of shape geometry
  Bound3f m_bound;

  /**
   * \brief Intersect the given ray against the geometry  
   * and return the traveled distance (INF if not exists).
   */
  virtual Float test_intersection(const Ray &ray) const = 0;

  /**
   * \brief Compute information of given intersection point.
   * FUTURE Use uv as alternative input parameter
   */
  virtual IntersectionPtr compute_intersection(const Point3f &pos) const = 0;

  /**
   * \brief Sample a point on the surface of the shape.
   * This function is primarly used for sampling 
   * the shape's associated area emitter.
   * It returns the sampled point, normal and pdf w.r.t. to area.
   */
  virtual ShapeSample sample(const Scalar2f &u) const = 0;

  /**
   * \brief Evaluate the pdf of intersection w.r.t. to area?.
   */
  virtual Float eval(const Intersection &its) const = 0;

  /**
   * \brief Return the surface area of shape.
   */
  virtual Float area() const = 0;

  virtual ~Shape() {
    delete m_emitter;
  }

protected:

  Shape(std::shared_ptr<BSDF> bsdf, Emitter *emitter)
    : bsdf(bsdf), m_emitter(emitter) {}
  
  Shape(Props props) {}

};

NAMESPACE_END