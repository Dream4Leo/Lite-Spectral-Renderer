#pragma once

#include <lsr/core/type.h>
#include <algorithm>
#include <vector>
#include <tuple>

NAMESPACE_BEGIN

/**
 * \brief Discrete distribution.
 */
class Discrete {
protected:

  // Cumulative distribution
  std::vector<Float> cdf;

public:

  /**
   * \brief Computes a cummulative distribution from input discrete weights.
   */
  Discrete(const std::vector<Float> &weights): cdf(weights.size() + 1, 0) {

    for (int i = 0; i < weights.size(); ++i) {
      cdf[i + 1] = cdf[i] + weights[i];
    }
    Float inv_norm = 1. / cdf.back();
    for (int i = 1; i < cdf.size(); ++i) {
      cdf[i] *= inv_norm;
    }
  }

  /**
   * \brief Generate a sample from discrete weights.
   * The sampled index and its pdf are returned.
   */
  std::tuple<int, Float> sample(Float u) const {
    
    auto it = std::upper_bound(cdf.begin(), cdf.end(), u);
    int id = it - cdf.begin() - 1;
    Float pdf = *it - *(it-1);
    return {id, pdf};
  }

  /**
   * \brief Evaluate the pdf of sampled index.
   */
  Float eval(int id) const {
    return cdf[id+1] - cdf[id];
  }
};

NAMESPACE_END