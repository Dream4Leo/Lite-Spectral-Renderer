#pragma once

#include <lsr/core/type.h>
#include <lsr/core/const.h>
#include <pugixml/pugixml.hpp>
#include <type_traits>
#include <algorithm>
#include <assert.h>
#include <stdio.h>
#include <ostream>

#define LOOP_SPECTRUM(i) for (int i = 0; i < n_samples; ++i)

NAMESPACE_BEGIN

#ifdef SPECTRAL_RENDERING
extern Spectrum wavelengths;
extern Spectrum CIE_X, CIE_Y, CIE_Z;
extern Float CIE_norm;
#endif

/**
 * \brief Basic spectral representation of transfered light.
 */
template <int n_samples>
class CoeffSpectrum {
public:

  // Coefficients of spectral basis functions
  Float c[n_samples];

  CoeffSpectrum() {
    LOOP_SPECTRUM(i) {
      c[i] = 0;
    }
  }

  CoeffSpectrum(Float s) {
    assert(!std::isnan(s));
    LOOP_SPECTRUM(i) {
      c[i] = s;
    }
  }

  CoeffSpectrum(const Float *s) {
    assert(s != nullptr); // and NaN not in s[]
    memcpy(c, s, n_samples * sizeof(Float));
  }

  CoeffSpectrum(const float *s) requires(!std::is_same_v<Float, float>) {
    assert(s != nullptr);
    LOOP_SPECTRUM(i) {
      c[i] = s[i];
    }
  }

  // Specialized code for course project <light radiance="1,1,1"/>
  CoeffSpectrum(Attr spectrum) {
  #ifdef SPECTRAL_RENDERING
    Float _c[3];
    sscanf(spectrum.value(), "%f,%f,%f", _c, _c+1, _c+2);
    from_rgb(_c);
  #else
    sscanf(spectrum.value(), "%f,%f,%f", c, c+1, c+2);
  #endif
  }

  CoeffSpectrum(Props props) {
  #ifdef SPECTRAL_RENDERING
    Float _c[3];
  #else
    Float *_c = c;
  #endif
    auto spectrum = props.attribute("value");
    // <name r="1" g="1" b="1"/>
    if (spectrum.empty()) {
      _c[0] = props.attribute("r").as_Float(1);
      _c[1] = props.attribute("g").as_Float(1);
      _c[2] = props.attribute("b").as_Float(1);
    }
    // <name value="1,1,1"/>
    else {
      // FUTURE deal with <name value="360nm:1, 370nm:1, 380nm:1 ..."> for spectral rendering
      sscanf(spectrum.value(), "%f,%f,%f", _c, _c+1, _c+2);
    }
  #ifdef SPECTRAL_RENDERING
    from_rgb(_c);
  #endif
  }

  void from_rgb(Float *rgb) {
  #ifdef SPECTRAL_RENDERING
    // FUTURE convert rgb to spectrum
  #else
    memcpy(c, rgb, 3 * sizeof(Float));
  #endif
  }

#ifdef SPECTRAL_RENDERING
  static void init() {}
  void from_table(const Float *x, const Float *y) {}
#endif

  void to_rgb(Float *data) const {
  #ifdef SPECTRAL_RENDERING
    /* Convert spectrum to XYZ */
    Float x = 0, y = 0, z = 0;
    LOOP_SPECTRUM(i) {
      x += CIE_X[i] * c[i];
      y += CIE_Y[i] * c[i];
      z += CIE_Z[i] * c[i];
    }
    x *= CIE_norm;
    y *= CIE_norm;
    z *= CIE_norm;

    /* Convert XYZ to ITU-R Rec. BT.709 linear RGB */
    data[0] =  3.240479f * x + -1.537150f * y + -0.498535f * z;
    data[1] = -0.969256f * x +  1.875991f * y +  0.041556f * z;
    data[2] =  0.055648f * x + -0.204043f * y +  1.057311f * z;
  #else
    memcpy(data, c, 3 * sizeof(Float));
  #endif
  }

  Float max() const {
  #ifdef SPECTRAL_RENDERING
    Float s = -INF;
    LOOP_SPECTRUM(i) {
      s = std::max(s, c[i]);
    }
    return s;
  #else
    return std::max(std::max(c[0], c[1]), c[2]);
  #endif
  }

  Float min() const {
  #ifdef SPECTRAL_RENDERING
    Float s = INF;
    LOOP_SPECTRUM(i) {
      s = std::min(s, c[i]);
    }
    return s;
  #else
    return std::min(std::min(c[0], c[1]), c[2]);
  #endif
  }

  Float luma() const {
  #ifdef SPECTRAL_RENDERING
    Float _c[3];
    to_rgb(_c);
    return 0.2126 * _c[0] + 0.7152 * _c[1] + 0.0722 * _c[2];
  #else
    return 0.2126 * c[0] + 0.7152 * c[1] + 0.0722 * c[2];
  #endif
  }

  Float operator[](int i) const {
    assert(i >= 0 && i < n_samples);
    return c[i];
  }
  friend std::ostream& operator<<(std::ostream &os, const CoeffSpectrum &s) {
    LOOP_SPECTRUM(i) {
      os << s[i] << " ";
    }
    return os;
  }
  
  CoeffSpectrum operator+(Float s) const {
    assert(!std::isnan(s));
    CoeffSpectrum m;
    LOOP_SPECTRUM(i) {
      m.c[i] = c[i] + s;
    }
    return m;
  }
  CoeffSpectrum operator+(const CoeffSpectrum &s) const {
    CoeffSpectrum m;
    LOOP_SPECTRUM(i) {
      m.c[i] = c[i] + s[i];
    }
    return m;
  }
  CoeffSpectrum& operator+=(Float s) {
    assert(!std::isnan(s));
    LOOP_SPECTRUM(i) {
      c[i] += s;
    }
    return *this;
  }
  CoeffSpectrum& operator+=(const CoeffSpectrum &s) {
    LOOP_SPECTRUM(i) {
      c[i] += s[i];
    }
    return *this;
  }

  CoeffSpectrum operator-(Float s) const {
    assert(!std::isnan(s));
    CoeffSpectrum m;
    LOOP_SPECTRUM(i) {
      m.c[i] = c[i] - s;
    }
    return m;
  }
  CoeffSpectrum operator-(const CoeffSpectrum &s) const {
    CoeffSpectrum m;
    LOOP_SPECTRUM(i) {
      m.c[i] = c[i] - s[i];
    }
    return m;
  }
  CoeffSpectrum& operator-=(Float s) {
    assert(!std::isnan(s));
    LOOP_SPECTRUM(i) {
      c[i] -= s;
    }
    return *this;
  }
  CoeffSpectrum& operator-=(const CoeffSpectrum &s) {
    LOOP_SPECTRUM(i) {
      c[i] -= s[i];
    }
    return *this;
  }

  CoeffSpectrum operator*(Float s) const {
    assert(!std::isnan(s));
    CoeffSpectrum m;
    LOOP_SPECTRUM(i) {
      m.c[i] = c[i] * s;
    }
    return m;
  }
  CoeffSpectrum operator*(const CoeffSpectrum &s) const {
    CoeffSpectrum m;
    LOOP_SPECTRUM(i) {
      m.c[i] = c[i] * s[i];
    }
    return m;
  }
  CoeffSpectrum& operator*=(Float s) {
    assert(!std::isnan(s));
    LOOP_SPECTRUM(i) {
      c[i] += s;
    }
    return *this;
  }
  CoeffSpectrum& operator*=(const CoeffSpectrum &s) {
    LOOP_SPECTRUM(i) {
      c[i] *= s[i];
    }
    return *this;
  }

  CoeffSpectrum operator/(Float s) const {
    assert(!std::isnan(s));
    CoeffSpectrum m;
    LOOP_SPECTRUM(i) {
      m.c[i] = c[i] / s;
    }
    return m;
  }
  CoeffSpectrum operator/(const CoeffSpectrum &s) const {
    CoeffSpectrum m;
    LOOP_SPECTRUM(i) {
      m.c[i] = c[i] / s[i];
    }
    return m;
  }
  CoeffSpectrum& operator/=(Float s) {
    assert(!std::isnan(s));
    LOOP_SPECTRUM(i) {
      c[i] /= s;
    }
    return *this;
  }
  CoeffSpectrum& operator/=(const CoeffSpectrum &s) {
    LOOP_SPECTRUM(i) {
      c[i] /= s[i];
    }
    return *this;
  }
};

NAMESPACE_END