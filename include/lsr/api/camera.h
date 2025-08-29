#pragma once

#include <lsr/core/common.h>
#include <lsr/api/film.h>

NAMESPACE_BEGIN

/**
 * \brief Abstract base class of all cameras.
 */
class Camera {
public:

  Film *m_film;

  /**
   * \brief Generate a ray through the given point on the film.
   * The point coordinate should be in pixel space [0,resolution).
   */
  virtual Ray generate_ray(Point2f p_film) const = 0;

  virtual ~Camera() {
    delete m_film;
  }

protected:

  Camera(Props props) {
    
    m_film = (Film*)MODULE(props, "film");
  }

};

NAMESPACE_END