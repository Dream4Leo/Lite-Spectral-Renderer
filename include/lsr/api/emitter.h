#pragma once

#include <lsr/core/common.h>

NAMESPACE_BEGIN

/**
 * \brief
 */
struct EmitterEval {
  
  Float pdf;
  Spectrum val;

  EmitterEval(Float pdf, const Spectrum &val): pdf(pdf), val(val) {}
};

/**
 * \brief Contains information of the sampled ray from emitter
 */
struct EmitterSample {

  Point3f pos;    // Sampled position on emitter
  Float pdf;      // PDF w.r.t. to solid angle or area?
  Vector3f dir;   // Normalized vector (-wi) from sampled position 
                  // to shading point
  Float dist;     // Distance from sampled position to shading point
  Vector3f normal;// Normal at sampled position (for pdf conversion
                  // of area and solid angle sampling)
  Float align;    // Align with 4 Floats
  Spectrum val;   // Emitted spectrum

  // FUTURE Add flag: sample w.r.t. to solid angle or to area?

  EmitterSample(const Point3f &pos, Float pdf, 
                const Vector3f &dir, Float dist, 
                const Vector3f &normal, const Spectrum &val)
    : pos(pos), pdf(pdf), dir(dir), dist(dist), normal(normal), val(val) {}
};

typedef std::unique_ptr<EmitterEval> EmitterEvalPtr;
typedef std::unique_ptr<EmitterSample> EmitterSamplePtr;


class Intersection;
class Shape;

/**
 * \brief Abstract base class of all emitters.
 */
class Emitter {
public:

  Shape *shape;
  
  // Index in discrete distribution
  int m_id;

  /**
   * \brief Sample a ray from the emitter to a given world point.
   * For area emitters, this function samples a point on the surface 
   * w.r.t. to the solid angle.
   * FUTURE For directional/point emitters, 
   */
  virtual EmitterSamplePtr sample(const Point3f &p, const Scalar2f &u) const = 0;

  /**
   * \brief Evaluate the emission and pdf from an emitter sample 
   * (described by 'its') to a given world point.
   * This function returns the spctrum that arrives at the given 
   * world point and the pdf w.r.t. to the solid angle.
   */
  virtual EmitterEvalPtr eval(
    const Point3f &p, const Intersection &its) const = 0;

  /**
   * \brief Returns the total emitted power in spectrum.
   */
  virtual Spectrum power() const = 0;

  /**
   * \brief Create a copy of the current emitter instance.
   * This is required when attaching an emitter profile to a mesh-like structure.
   * Due to the design of our emitter interface, an emitter cannot be associated 
   * with more than one shape instance (member Emitter::shape).
   * Therefore, a deep copy is mandatory.
   */
  virtual Emitter* copy() const = 0;

  virtual ~Emitter() {}

protected:

  Emitter(Props props) {
    shape = nullptr;
  }

};

NAMESPACE_END