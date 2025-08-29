#include <lsr/api/sampler.h>

NAMESPACE_BEGIN

/**
 * \brief Low discrepancy sampler.
 */
class LowDiscrep: public Sampler {
protected:

  // Maximum dimension of each sample generated. 
  int m_dims;

  // Current dimension
  int m_dim;

  // Index of current sample
  int m_sample_id;

  // Fallback sample generator when requested dimensions exceed maximum storage.
  UniformFloat m_random;

  // Stores samples of each dimension (m_sample[m_dim][m_sample_id])
  std::vector<std::vector<Float>> m_samples;

public:

  LowDiscrep(Props props): Sampler(props), m_random() {
    
    m_dims = props.attribute("max_dim").as_int(4);
    
    m_dim = 0;
    m_sample_id = 0;

    m_samples.resize(m_dims);

    for (auto &samples: m_samples) {
      samples.resize(m_spp);
    }
  }

  LowDiscrep(const LowDiscrep &ld): Sampler(ld.m_spp),
    m_dims(ld.m_dims), m_dim(ld.m_dim), m_sample_id(ld.m_sample_id), 
    m_random(), m_samples(ld.m_samples) {}

  void generate() {

    m_dim = 0;
    m_sample_id = 0;

    UniformInt64 random;
    std::mt19937 rng(std::random_device{}());

    // Loop for each dimension
    for (auto &samples: m_samples) {
      
      // Generate the component value for each sample
      for (int i = 0; i < m_spp; ++i) {
      
      #ifdef DOUBLE_PRECISION
        uint64_t scramble = random.get() & 0xFFFFFFFF;
        samples[i] = radical_inverse_to_double(i, scramble);
      #else
        uint32_t scramble = random.get() & 0xFFFFFFFF;
        samples[i] = radical_inverse_to_single(i, scramble);
      #endif
      
      }

      // Shuffle
      std::shuffle(samples.begin(), samples.end(), rng);
    }
  }

  Float get_1d() {
    
    if (m_dim < m_dims)
      return m_samples[m_dim++][m_sample_id];
    
    return m_random.get();
  }

  Scalar2f get_2d() {
    return Scalar2f(get_1d(), get_1d());
  }

  void next() {
    m_dim = 0;
    m_sample_id += 1;
  }

  LowDiscrep* copy() {
    return new LowDiscrep(*this);
  }

protected:

  /**
   * \brief Van der Corput radical inverse in base 2 with single precision.
   */
  inline float radical_inverse_to_single(uint32_t n, uint32_t scramble = 0U) {
    /* Efficiently reverse the bits in 'n' using binary operations */
  #if (defined(__GNUC__) && (__GNUC__ > 4 || (__GNUC__ == 4 && __GNUC_MINOR__ >= 2))) || defined(__clang__)
    n = __builtin_bswap32(n);
  #else
    n = (n << 16) | (n >> 16);
    n = ((n & 0x00ff00ff) << 8) | ((n & 0xff00ff00) >> 8);
  #endif
    n = ((n & 0x0f0f0f0f) << 4) | ((n & 0xf0f0f0f0) >> 4);
    n = ((n & 0x33333333) << 2) | ((n & 0xcccccccc) >> 2);
    n = ((n & 0x55555555) << 1) | ((n & 0xaaaaaaaa) >> 1);

    // Account for the available precision and scramble
    n = (n >> (32 - 24)) ^ (scramble & ~-(1 << 24));

    return (float) n / (float) (1U << 24);
  }

  /**
   * \brief Van der Corput radical inverse in base 2 with double precision.
   */
  inline double radical_inverse_to_double(uint64_t n, uint64_t scramble = 0ULL) {
    /* Efficiently reverse the bits in 'n' using binary operations */
  #if (defined(__GNUC__) && (__GNUC__ > 4 || (__GNUC__ == 4 && __GNUC_MINOR__ >= 2))) || defined(__clang__)
    n = __builtin_bswap64(n);
  #else
    n = (n << 32) | (n >> 32);
    n = ((n & 0x0000ffff0000ffffULL) << 16) | ((n & 0xffff0000ffff0000ULL) >> 16);
    n = ((n & 0x00ff00ff00ff00ffULL) << 8)  | ((n & 0xff00ff00ff00ff00ULL) >> 8);
  #endif
    n = ((n & 0x0f0f0f0f0f0f0f0fULL) << 4)  | ((n & 0xf0f0f0f0f0f0f0f0ULL) >> 4);
    n = ((n & 0x3333333333333333ULL) << 2)  | ((n & 0xccccccccccccccccULL) >> 2);
    n = ((n & 0x5555555555555555ULL) << 1)  | ((n & 0xaaaaaaaaaaaaaaaaULL) >> 1);

    // Account for the available precision and scramble
    n = (n >> (64 - 53)) ^ (scramble & ~-(1LL << 53));

    return (double) n / (double) (1ULL << 53);
  }
};

EXPORT(LowDiscrep);
NAMESPACE_END