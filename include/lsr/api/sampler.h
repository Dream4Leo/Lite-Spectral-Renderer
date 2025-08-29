#pragma once

#include <lsr/core/common.h>
#include <random>

NAMESPACE_BEGIN

/**
 * \brief Abstract base class of all samplers.
 */
class Sampler {
public:

  // Number of samples per pixel
  const int m_spp;

  /**
   * \brief Generate samples in an infinite dimensional unit hypercube for one pixel.
   */
  virtual void generate() = 0;

  /**
   * \brief Retrieve the next compenent value from current sample..
   */
  virtual Float get_1d() = 0;

  /**
   * \brief Retrieve the next two compenent values from current sample.
   */
  virtual Scalar2f get_2d() = 0;

  /**
   * \brief Signal completion of current sample and 
   * usage of next sample in subsequent get_xd calls.
   */
  virtual void next() = 0;
  
  /**
   * \brief Create a copy of the current sampler instance 
   * (for each parallel rendering block).
   */
  virtual Sampler* copy() = 0;

  virtual ~Sampler() {}

protected:
  
  Sampler(Props props)
    : m_spp(props.attribute("spp").as_int(4)) {}

  /**
   * \brief Used in copy constructor of derived class.
   */
  Sampler(int spp): m_spp(spp) {}

};

/**
 * \brief Basic uniform random number generator.
 */
class UniformFloat {
protected:

  std::uniform_real_distribution<Float> m_distr;
  std::mt19937 m_rng;

public:

  UniformFloat(int seed = std::random_device{}(), Float l = 0, Float r = 1-1e-4)
    : m_distr(l, r), m_rng(seed) {}

  Float get() {
    return m_distr(m_rng);
  }
};

class UniformInt64 {
protected:

  std::uniform_int_distribution<uint64_t> m_distr;
  std::mt19937_64 m_rng;

public:

  UniformInt64(int seed = std::random_device{}(), uint64_t l = 0, uint64_t r = UINT64_MAX)
    : m_distr(l, r), m_rng(seed) {}

  uint64_t get() {
    return m_distr(m_rng);
  }
};


NAMESPACE_END