#ifndef ZAKIROV_BASE_TYPES_HPP
#define ZAKIROV_BASE_TYPES_HPP

namespace zakirov {
  struct point_t {
    double x;
    double y;
  };

  struct rectangle_t {
    double width;
    double height;
    point_t pos;
  };
}

#endif
