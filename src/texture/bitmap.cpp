#include <lsr/api/texture.h>

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

NAMESPACE_BEGIN

/**
 * \brief Bitmap texture.
 */
template <typename T>
class Bitmap: public Texture<T> {
protected:

  // pixel data (stb_image supports single precision only, thus not using Float)
  float *m_data;

  int m_width, m_height, m_channels;
  
  // TODO Setup interpolation and border mode
  // enum {NEAREST, BILINEAR} m_interp_mode;
  // enum {REPEAT, CLAMP, MIRROR} m_border_mode;

public:

  Bitmap(Props props): Texture<T>(props) {
    
    std::string filepath = props.attribute("filepath").value();
    if (filepath.empty())
      log_error << "Module texture(bitmap) does not have a filepath specification.";

    filepath = FILE_RESOLVE(filepath);
    int channels;
    
    if constexpr (std::is_same_v<T, Float>)
      m_channels = 1;
    else if constexpr (std::is_same_v<T, Spectrum>)
      m_channels = SPECTRUM_SAMPLES;
    else
      throw("Bitmap constuctor not implemented.");
    
    stbi_set_flip_vertically_on_load(true);
    m_data = stbi_loadf(filepath.c_str(), &m_width, &m_height, &channels, m_channels);
  }

  T eval(const Point2f &uv) const {
    
    // Default to repeat mode
    int x = std::min(int((uv.x - floor(uv.x)) * m_width), m_width - 1), 
        y = std::min(int((uv.y - floor(uv.y)) * m_height), m_height - 1);
    int offset = (y * m_width + x) * m_channels;
    
    if constexpr (std::is_same_v<T, Float>)
      return m_data[offset];
    else if constexpr (std::is_same_v<T, Spectrum>)
      return T(m_data + offset);
    else
      throw("Bitmap eval() not implemented.");
  }

  T max() const {
    T m(-INF), texel;
    for (int i = 0; i < m_width * m_height * m_channels; i += m_channels) {
      
      if constexpr (std::is_same_v<T, Float>) {
        m = m_data[i];
      }
      else if constexpr (std::is_same_v<T, Spectrum>){
        texel.from_rgb(m_data + i);
        for (int j = 0; j < SPECTRUM_SAMPLES; ++j)
          m.c[j] = std::max(m.c[j], texel.c[j]);
      }
      else {
        throw("Bitmap max() not implemented.");
      }
    }
    return m;
  }

  ~Bitmap() {
    stbi_image_free(m_data);
  }

};

EXPORT_T(Bitmap, Spectrum);
EXPORT_T(Bitmap, Float);
NAMESPACE_END