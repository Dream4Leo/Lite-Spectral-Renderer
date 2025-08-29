#include <lsr/api/sampler.h>

NAMESPACE_BEGIN

/**
 * \brief Uniform sampler that generates each component independently.
 */
class Independent: public Sampler {
protected:

  UniformFloat m_random;

public:

  Independent(Props props): Sampler(props), 
    m_random(props.attribute("seed").as_int(std::random_device{}())) {}

  Independent(const Independent &id): Sampler(id.m_spp), 
    m_random() {}

  void generate() {
    // Do nothing
    // Independent samples are generated on-the-fly
  }

  Float get_1d() {
    return m_random.get();
  }

  Scalar2f get_2d() {
    return Scalar2f(get_1d(), get_1d());
  }

  void next() {}

  Independent* copy() {
    return new Independent(*this);
  }

};

EXPORT(Independent);
NAMESPACE_END