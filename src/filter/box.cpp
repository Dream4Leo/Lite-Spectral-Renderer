#include <lsr/api/filter.h>

NAMESPACE_BEGIN

/**
 * \brief Box filter.
 */
class Box: public Filter {
public:

  Box(Props props): Filter(props) {}

  Float eval(const Vector2f &delta_p) const {
    // Assumed quried position within filter support
    return 1;
  }

};

EXPORT(Box);
NAMESPACE_END