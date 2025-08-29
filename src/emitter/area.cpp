#include <lsr/api/emitter.h>
#include <lsr/api/shape.h>

// #define TEXTURED_EMISSION

NAMESPACE_BEGIN

/**
 * \brief Diffuse area light.
 */
class Area: public Emitter {
protected:
  
#ifdef TEXTURED_EMISSION
  // Use shared pointer to avoid copying textured radiance
  std::shared_ptr<Texture<Spectrum>> m_radiance;
#else
  Spectrum m_radiance;
#endif

public:

  Area(Props props): Emitter(props) {

    if (std::string(props.name()) == "light") {
      // Specialized code for course project where emitters within an obj 
      // are documented as <light radiance="1,1,1"/>
      // In such case no further shape information is provided.

      auto radiance = props.attribute("radiance");
      if (radiance.empty())
        log_error << "Module emitter(area) does not have radiance specification.";

    #ifdef TEXTURED_EMISSION
      m_radiance = std::shared_ptr<Texture<Spectrum>>(
        load_texture<Spectrum>(radiance)
      );
    #else
      m_radiance = Spectrum(radiance);
    #endif
    }
    else {
      // The default format is having a shape module within the emitter, i.e., 
      // <emitter type="area">
      //   <radianace type="bitmap" filepath="path/to/img"/>
      //   or,
      //   <radiance (type="const") value="1,1,1"/>
      //   <shape type="..."/>
      // </emitter>
      // 
      // 2025-08 Review:
      // I think it is not a good idea to have emitter(shape)
      // Should follow mitsuba and only allow shape(emitter)
    #ifdef TEXTURED_EMISSION
      m_radiance = std::shared_ptr<Texture<Spectrum>>(
        load_texture<Spectrum>(props.child("radiance"), Spectrum(1))
      );
    #else
      auto radiance = props.child("radiance").attribute("value");
      if (radiance.empty())
        m_radiance = Spectrum(1);
      else
        m_radiance = Spectrum(radiance);
    #endif

      if (std::string(props.child("shape").attribute("type").value()) == "obj")
        log_error << "Does not support association of shape(obj) to emitter(area).";

      auto shapes = (std::vector<Shape*>*)MODULE(props, "shape");
      shape = shapes->front();
      shape->m_emitter = this;
      delete shapes;
    }
  }

  EmitterSamplePtr sample(const Point3f &p, const Scalar2f &u) const {
  
    auto [pos, normal, uv, pdf] = shape->sample(u);
    Vector3f dir = p - pos;

    Float dist2 = dir.len_sqr(), dist = sqrt(dist2);
    dir /= dist;

    Float cosp = dir.dot(normal);
    if (cosp <= ITS_EPS)
      return nullptr;

    Float dA_dw = dist2 / cosp;
    
    return std::make_unique<EmitterSample>(
      pos, 
      pdf * dA_dw, 
      dir, 
      dist, 
      normal, 
    #ifdef TEXTURED_EMISSION
      m_radiance->eval(uv)
    #else
      m_radiance
    #endif
    );
  }

  EmitterEvalPtr eval(const Point3f &p, const Intersection &its) const {
    
    Float pdf = shape->eval(its);
    Vector3f dir = p - its.pos;
    
    Float dist2 = dir.len_sqr();
    dir /= sqrt(dist2);

    Float cosp = dir.dot(its.frame.n);
    if (cosp <= ITS_EPS)
      return nullptr;
    
    Float dA_dw = dist2 / cosp;

    return std::make_unique<EmitterEval>(
      pdf * dA_dw, 
    #ifdef TEXTURED_EMISSION
      m_radiance->eval(its.uv)
    #else
      m_radiance
    #endif
    );
  }

  Spectrum power() const {
  #ifdef TEXTURED_EMISSION
    return m_radiance->max() * shape->area();
  #else
    return m_radiance * shape->area();
  #endif
  }

  Area* copy() const {
    return new Area(*this);
  }
};

EXPORT(Area);
NAMESPACE_END