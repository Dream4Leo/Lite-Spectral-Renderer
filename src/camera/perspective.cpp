#include <lsr/api/camera.h>

NAMESPACE_BEGIN

class Perspective: public Camera {
protected:
  // Camera position, in other words the optical center
  Point3f m_pos;
  
  // Left-hand camera frame, scaled for fast camera-to-world conversion
  // Ray(pos = m_pos, dir = m_frame.n) points to film center
  Frame m_frame;

public:

  Perspective(Props props): Camera(props), 
    m_pos(props.child("eye")) {

    if (props.child("eye").empty() || props.child("lookat").empty())
      log_error << "Module camera(perspective) does not have an eye/lookat specification.";
    
    Point3f target(props.child("lookat"));
    
    Vector3f up = props.child("up").empty() ? 
      Vector3f(0, 1, 0) : Vector3f(props.child("up"));

    Vector3f n = (target - m_pos).normalize();
    if (PARALLEL(n, up))
      log_error << "Camera up vector aligned with view direction.";

    Vector3f u = n.cross(up).normalize(),
             v = u.cross(n).normalize();
    
    Float fovy = props.attribute("fovy").as_Float(90);
    Float v_scale = std::tan(fovy / 2 * PI / 180);

    m_frame.n = n;
    m_frame.u = u * v_scale * m_film->m_aspect_ratio;
    m_frame.v = v * v_scale;
  }

  Ray generate_ray(Point2f p_film) const {
    // Convert [0,resolution) to [-1,1)
    p_film = p_film * m_film->m_normalize - 1;
    return Ray(m_pos, m_frame.n + m_frame.u * p_film.x + m_frame.v * p_film.y);
  }
};

EXPORT(Perspective);
NAMESPACE_END