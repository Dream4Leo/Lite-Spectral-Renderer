#include <lsr/api/bsdf.h>

#define BLINN_PHONG

NAMESPACE_BEGIN

/**
 * \brief Blinn-Phong or Phong reflection model.
 * The reflection model is controlled by BLINN_PHONG option
 */
class Phong: public BSDF {
protected:

  // Diffuse reflection
  Texture<Spectrum> *m_diffuse_reflectance;
  
  // Glossy reflection
  Texture<Spectrum> *m_specular_reflectance;

  // Shinness / glossy lobe
  Texture<Float> *m_exponent;

public:
  
  Phong(Props props): BSDF(props) {
    
    m_diffuse_reflectance = load_texture<Spectrum>(props.child("diffuse_reflectance"), 1);
    m_specular_reflectance = load_texture<Spectrum>(props.child("specular_reflectance"), 1);

    Spectrum diffuse_max = m_diffuse_reflectance->max(),
             specular_max = m_specular_reflectance->max();
    
    Float maximum = (diffuse_max + specular_max).max();
    if (maximum > 1) {
      log_warn << "Phong BSDF (" << props.attribute("name").as_string("anonymous") 
        << ") violates energy conservation. Auto scaling enabled.";
      Float scale = 1 / maximum;
      m_diffuse_reflectance = new Scale<Spectrum>(m_diffuse_reflectance, scale);
      m_specular_reflectance = new Scale<Spectrum>(m_specular_reflectance, scale);
    }

    m_exponent = load_texture<Float>(props.child("exponent"), 1);
  #ifdef BLINN_PHONG
    m_exponent = new Scale<Float>(m_exponent, 4);
  #endif
  }

  BSDFSamplePtr sample(Scalar2f u, const Vector3f &wo,const Point2f &uv) const {
    
    if (wo.z <= 0.0)
      return nullptr;

    Spectrum diffuse = m_diffuse_reflectance->eval(uv);
    Spectrum specular = m_specular_reflectance->eval(uv);

    Float specular_weight = eval_specular_weight(diffuse, specular);
    Float exponent = m_exponent->eval(uv);

    Vector3f wi;

    /* Sample glossy lobe */
    if (u.x < specular_weight) {

      u.x /= specular_weight;
      Float cosh = pow(u.y, 1 / (exponent + 1)), 
            sinh = sqrt(1 - cosh * cosh), 
            phi = _2PI * u.x;
    
    #ifdef BLINN_PHONG
      // Sample half vector
      Vector3f h(sinh * cos(phi), sinh * sin(phi), cosh);
      wi = reflect(wo, h);
    #else
      // Sample reflection lobe directly
      wi = Vector3f(sinh * cos(phi), sinh * sin(phi), cosh);
      wi = Frame(reflect(wo)).to_world(wi);
    #endif

      if (wi.z <= 0.0)
        return nullptr;
    }
    /* Sample diffuse lobe */
    else {
      u.x = (u.x - specular_weight) / (1 - specular_weight);
      wi = to_cosine_hemisphere(u);
    }
    
    return std::make_unique<BSDFSample>(
      wi, 
      pdf(wi, wo, specular_weight, exponent), 
      val(wi, wo, diffuse, specular, exponent)
    );
  }

  BSDFEvalPtr eval(const Vector3f &wi, const Vector3f &wo, const Point2f &uv) const {
    
    if (wi.z <= 0.0 || wo.z <= 0.0)
      return nullptr;

    Spectrum diffuse = m_diffuse_reflectance->eval(uv);
    Spectrum specular = m_specular_reflectance->eval(uv);

    Float specular_weight = eval_specular_weight(diffuse, specular);
    Float exponent = m_exponent->eval(uv);

    return std::make_unique<BSDFEval>(
      pdf(wi, wo, specular_weight, exponent), 
      val(wi, wo, diffuse, specular, exponent)
    );
  }

  bool is_delta() const {
    return false;
  }

  ~Phong() {
    delete m_diffuse_reflectance;
    delete m_specular_reflectance;
    delete m_exponent;
  }

protected:

  inline Float pdf(const Vector3f &wi, const Vector3f &wo, 
    Float specular_weight, Float exponent) const {
    
    Float diffuse_pdf = INV_PI * wi.z;
    
  #ifdef BLINN_PHONG
    Vector3f h = (wi+wo).normalize();
    Float specular_pdf = h.z <= 0.0 ? 0.0 
      : (exponent + 1) * INV_2PI * pow(h.z, exponent) / wi.dot(h) / 4;
  #else
    Float alpha = reflect(wo).dot(wi);
    Float specular_pdf = alpha <= 0.0 ? 0.0 
      : (exponent + 1) * INV_2PI * pow(alpha, exponent);
  #endif
    
    return specular_weight * specular_pdf + (1 - specular_weight) * diffuse_pdf;
  }

  inline Spectrum val(const Vector3f &wi, const Vector3f &wo, 
    const Spectrum &diffuse, const Spectrum &specular, Float exponent) const {

  #ifdef BLINN_PHONG
    Float alpha = (wi+wo).normalize().z;
    // Float specular_norm = (exponent + 2) * (exponent + 4) * INV_2PI 
    //                       / (exponent + exp2(-exponent/2)) / 4;
    Float specular_norm = (exponent + 2) * INV_2PI 
                          / (2 - exp2(-exponent/2)) / 2;
  #else
    Float alpha = reflect(wo).dot(wi);
    Float specular_norm = (exponent + 2) * INV_2PI;
  #endif

    return (
      diffuse * INV_PI + (alpha <= 0.0 ? 0.0 : 
      specular * (specular_norm * pow(alpha, exponent)))
    ) * wi.z;
  }

  inline Float eval_specular_weight(const Spectrum &diffuse, const Spectrum &specular) const {
    Float d = diffuse.luma(), 
          s = specular.luma();
    return (d + s != 0.0) ? s / (d + s) : 0.0;
  }

};

EXPORT(Phong);
NAMESPACE_END