#pragma once

#include <lsr/core/macro.h>

NAMESPACE_BEGIN

// Floating point precision
#if defined(DOUBLE_PRECISION)
#define TINYOBJLOADER_USE_DOUBLE
#define as_Float as_double
typedef double Float;
#else
#define as_Float as_float
typedef float Float;
#endif

// Spectral representation
template <int n_samples> class CoeffSpectrum;
// #define SPECTRAL_RENDERING
#ifdef SPECTRAL_RENDERING
  #ifndef SPECTRUM_SAMPLES
  #define SPECTRUM_SAMPLES 32
  #endif
typedef CoeffSpectrum<SPECTRUM_SAMPLES> Spectrum;
#else
#define SPECTRUM_SAMPLES 3
typedef CoeffSpectrum<3> Spectrum;
#endif

NAMESPACE_END

// XML node typdef
namespace pugi {
  class xml_node;
  class xml_attribute;
}
NAMESPACE_BEGIN
  typedef pugi::xml_node Props;
  typedef pugi::xml_attribute Attr;
NAMESPACE_END