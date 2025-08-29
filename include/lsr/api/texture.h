#pragma once

#include <type_traits>
#include <lsr/core/common.h>

NAMESPACE_BEGIN

/**
 * \brief Abstract base class of all textures.
 */
template <typename T>
class Texture {
public:

  /**
   * \brief Evaluate the texture at a 2D texcoord.
   */
  virtual T eval(const Point2f &uv) const = 0;
  
  /**
   * \brief Evaluate the maximum value of each component (channel)
   * in the texture.
   * 
   * Primarily used for energy conservation.
   */
  virtual T max() const = 0;

  virtual ~Texture() {}

protected:

  Texture() {}

  Texture(Props props) {}
};

/**
 * \brief Texture as a single constant value.
 */
template <typename T>
class Constant: public Texture<T> {
protected:

  // The constant value
  const T m_val;

public:

  Constant(const T &val): Texture<T>(), m_val(val) {}

  Constant(Props props): Texture<T>(props), m_val(props) {}
  
  // Overriding Constant<Float> texture constructor 
  // due to a different constructor behavior of Float
  Constant(Props props) requires(std::is_same_v<T, Float>)
    : Texture<T>(props), m_val(props.attribute("value").as_Float()) {}
  
  T eval(const Point2f &uv) const {
    return m_val;
  }

  T max() const {
    return m_val;
  }

};

template <typename T>
class Scale: public Texture<T> {
protected:

  Texture<T> *m_texture;
  
  Float m_scale;

public:

  Scale(Props props): Texture<T>(props) {
    m_texture = MODULE(props, "texture");
    m_scale = check(props.attribute("scale").as_Float(1));
  }

  Scale(Texture<T> *texture, Float scale): Texture<T>() {
    
    if (texture == nullptr)
      log_error << "Cannot warp an empty texture.";
    
    m_texture = texture;
    m_scale = check(scale);
  }

  T eval(const Point2f &uv) const {
    return m_texture->eval(uv) * m_scale;
  }

  T max() const {
    return m_texture->max() * m_scale;
  }

  ~Scale() {
    delete m_texture;
  }

protected:

  Float check(Float scale) {

    if (std::isnan(scale))
      log_error << "Invalid scale factor: " << scale;
    
    if (scale <= 0)
      log_warn << "Unexpected scale factor: " << scale;
    
    return scale;
  }

};

/**
 * \brief Load a texture module instance.
 * If the module is not provided, a constant texture 
 * with default value will be instantiated.
 * 
 * FUTURE Setup map<string, Texture<T>*> to avoid duplicated texture loads.
 */
template <typename T>
Texture<T>* load_texture(Props props, T default_val) {

  if (props.empty())
    return new Constant<T>(default_val);

  std::string type = props.attribute("type").value();
  if (type.empty() || type == "const")
    return new Constant<T>(props);
  
  return (Texture<T>*)MODULE<T>(props);
}

/**
 * \brief Loading attribute value as constant texture.
 * External checks of attr validity is required.
 */
template <typename T>
Texture<T>* load_texture(Attr attr) {
  return new Constant<T>(attr);
}

NAMESPACE_END