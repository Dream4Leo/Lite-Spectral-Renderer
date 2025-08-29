#pragma once

#include <lsr/core/common.h>

NAMESPACE_BEGIN

/**
 * \brief Abstract base class of all pixel reconstruction filters.
 */
class Filter {
public:

  // Radius of the filter support along x,y axis
  const Float m_rx, m_ry;

  // Precomputed inverse for performance
  // const Scalar2f m_inv_radius;

  /**
   * \brief Evaluate the sample weight given its offset to the center of filter support.
   */
  virtual Float eval(const Vector2f &delta_p) const = 0;

  virtual ~Filter() {}

protected:

  Filter(Props props)
    : m_rx(props.child("radius").attribute("x").as_Float(0.99)),
      m_ry(props.child("radius").attribute("y").as_Float(0.99)) {
    
    // Manually restricting a sample's contribution to 4 pixels
    assert(m_rx < 1 && m_ry < 1);
  }

};

NAMESPACE_END