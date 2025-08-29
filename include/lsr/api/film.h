#pragma once

#include <lsr/core/common.h>
#include <lsr/api/filter.h>

NAMESPACE_BEGIN

struct FilmSampleRecord {
  Spectrum val;
  Float weight;
};

/**
 * \brief Records sample values in pixels.
 */
class Film {
public:

  // Number of horizontal and vertical pixels
  const int m_width, m_height;

  // Precomputed scale factor, which equals 2/m_resolution
  const Scalar2f m_normalize;

  // Width by height
  const Float m_aspect_ratio;

protected:
  
  // Pixel reconstruction function
  Filter *m_filter;

  // Weighted sample values
  std::vector<FilmSampleRecord> m_pixels;

public:
  
  /**
   * \brief Add a sample's contribution to pixels.
   * The pixel range to update is determined by the support of 
   * filter, and is also restricted within the rendering block.
   */
  void add_sample(const Point2f &p_film, const Spectrum &L) {
    
    // Box filter in mitsuba style for comparison only
    // TODO make compatible with lsr interface
    // int x = std::min(int(p_film.x), m_width - 1);
    // int y = std::min(int(p_film.y), m_height - 1);
    // auto &pixel = m_pixels[y * m_width + x];
    // pixel.val += L;
    // pixel.weight += 1;
    // return;

    Point2f p = p_film - 0.5;

    int xl = (int)p_film.x / BLOCK * BLOCK, xr = xl + BLOCK - 1,
        yl = (int)p_film.y / BLOCK * BLOCK, yr = yl + BLOCK - 1;

    xl = std::max((int) ceil(p.x - m_filter->m_rx), xl);
    xr = std::min((int)floor(p.x + m_filter->m_rx), xr);
    yl = std::max((int) ceil(p.y - m_filter->m_ry), yl);
    yr = std::min((int)floor(p.y + m_filter->m_ry), yr);
    
    // Add sample to each pixel (x,y)
    // TODO Optimize speed
    for (int y = yl; y <= yr; ++y) {
      for (int x = xl; x <= xr; ++x) {
        Float weight = m_filter->eval(Vector2f(p.x - x, p.y - y));
        auto &pixel = m_pixels[y * m_width + x];
        pixel.val += L * weight;
        pixel.weight += weight;
      }
    }
  }

  /**
   * \brief Encode the reconstructed pixel data as an image and write to disk.
   */
  virtual bool write(std::string filepath) = 0;

  virtual ~Film() {
    delete m_filter;
  }

protected:

  Film(Props props)
    : m_width(props.attribute("width").as_int(512)), 
      m_height(props.attribute("height").as_int(512)),
      m_normalize(2.0 / m_width, 2.0 / m_height), 
      m_aspect_ratio((Float)m_width / (Float)m_height),
      m_pixels(m_width*m_height, {0.0, 0.0}) {
    
    m_filter = (Filter*)MODULE(props, "filter", "gaussian");
  }

};

NAMESPACE_END