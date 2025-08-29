#include <lsr/api/filter.h>

NAMESPACE_BEGIN

/**
 * \brief 2D Gaussian filter.
 */
class Gaussian: public Filter {
protected:

  const Float m_alpha;
  const Scalar2f m_exp;

public:

  Gaussian(Props props): Filter(props), 
    m_alpha(props.attribute("alpha").as_Float(1)),
    m_exp(
      std::exp(-m_alpha * m_rx * m_rx),
      std::exp(-m_alpha * m_ry * m_ry)
    ) {}

  Float eval(const Vector2f &delta_p) const {
    return gaussian_1d(delta_p.x, m_exp.x) * gaussian_1d(delta_p.y, m_exp.y);
  }

  Float gaussian_1d(Float x, Float exp) const {
    return std::exp(-m_alpha * x * x) - exp;
  }

};

EXPORT(Gaussian);
NAMESPACE_END