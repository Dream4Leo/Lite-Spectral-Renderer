#include <lsr/api/film.h>
#include <tinyexr/tinyexr.h>

NAMESPACE_BEGIN

/**
 * \brief High-dynamic-range film.
 * Write image in EXR format.
 */
class HDR: public Film {
public:

  HDR(Props props): Film(props) {}

  bool write(std::string filepath) {

    filepath = std::filesystem::path(filepath).replace_extension("exr").string();

    int num_pixels = m_pixels.size();
    int channels = 3;
    std::vector<Float> image(num_pixels * channels, 0);

    // Convert spectral representation to RGB
    for (int i = 0; i < num_pixels; ++i) {
      auto &pixel = m_pixels[i];
      (pixel.val / pixel.weight).to_rgb(&image[i*channels]);
    }

    // Reverse image along y axis
    for (int i = 0; i < m_height / 2; ++i) {
      std::swap_ranges(image.begin() + i * m_width * channels,
                       image.begin() + (i + 1) * m_width * channels,
                       image.begin() + (m_height - i - 1) * m_width * channels);
    }

    // Write to disk
    int error_code = SaveEXR(image.data(), m_width, m_height, channels, 0, filepath.c_str(), NULL);

    // SaveEXR returns 0 if success
    return !error_code;
  }
};

EXPORT(HDR);
NAMESPACE_END