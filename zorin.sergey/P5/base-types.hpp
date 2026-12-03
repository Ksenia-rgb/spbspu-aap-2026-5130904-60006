#ifndef ZORIN_BASE_TYPES_HPP
#define ZORIN_BASE_TYPES_HPP

namespace zorin
{
  struct point_t
  {
    double x;
    double y;
  };

  struct rectangle_t
  {
    double width;
    double height;
    point_t pos;
  };
}

#endif
