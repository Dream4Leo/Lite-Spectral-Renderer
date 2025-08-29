#include <lsr/api/bsdf.h>

NAMESPACE_BEGIN

/**
 * \brief Dielectric reflectrion model for perfectly smooth interface.
 */
class Dielectric: public BSDF {
protected:

  Texture<Spectrum> *m_specular_reflectance;

  Texture<Spectrum> *m_specular_transmittance;
  
  // Index of refraction and its inverse
  Float m_eta, m_inv_eta;

public:

  Dielectric(Props props): BSDF(props) {

    m_specular_reflectance = load_texture<Spectrum>(props.child("specular_reflectance"), 1);
    m_specular_transmittance = load_texture<Spectrum>(props.child("specular_transmittance"), 1);

    m_eta = props.attribute("eta").as_Float(1);
    
    if (m_eta == 0.0)
      log_error << "Invalid ior: " << m_eta;
    if (m_eta < 0.0)
      log_warn << "Unexpected ior: " << m_eta;
    
    m_inv_eta = 1.0 / m_eta;
  }

  BSDFSamplePtr sample(Scalar2f u, const Vector3f &wo, const Point2f &uv) const {
    
    Float F = fresnel_dielectric(wo.z);

    if (u.x < F) {
      return std::make_unique<BSDFSample>(
        reflect(wo),
        F,
        m_specular_reflectance->eval(uv) * F
      );
    }
    else {
      return std::make_unique<BSDFSample>(
        refract(wo),
        1 - F,
        m_specular_transmittance->eval(uv) * (1 - F)
      );
    }
  }

  BSDFEvalPtr eval(const Vector3f &wi, const Vector3f &wo, const Point2f &uv) const {
    return nullptr;
  }

  bool is_delta() const {
    return true;
  }

  ~Dielectric() {
    delete m_specular_reflectance;
    delete m_specular_transmittance;
  }

protected:

  Float fresnel_dielectric(Float cos_wo) const {
    
    Float eta = cos_wo > 0 ? m_inv_eta : m_eta;
    Float cos_wi2 = 1 - (1 - cos_wo * cos_wo) * (eta * eta);
    
    // Check for total internal reflection
    if (cos_wi2 <= 0.0)
      return 1.0;
    
    cos_wo = abs(cos_wo);
    Float cos_wi = sqrt(cos_wi2);

    Float rs = (cos_wo - eta * cos_wi) / (cos_wo + eta * cos_wi);
    Float rp = (cos_wi - eta * cos_wo) / (cos_wi + eta * cos_wo);
    
    return 0.5 * (rs * rs + rp * rp);
  }

  Vector3f refract(const Vector3f &wo) const {
    
    Float eta = wo.z > 0 ? m_inv_eta : m_eta;
    Float cos_wi2 = 1 - (1 - wo.z * wo.z) * (eta * eta);
    
    return Vector3f(-eta * wo.x, -eta * wo.y, 
                    (wo.z > 0 ? -1 : 1) * sqrt(cos_wi2));
  }

};

EXPORT(Dielectric);
NAMESPACE_END