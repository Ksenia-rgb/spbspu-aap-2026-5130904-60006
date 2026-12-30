#ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP

#include <cstddef>
#include <iosfwd>
#include "base-types.hpp"

namespace batyushov
{
  class Shape;

  void printFrame(std::ostream & output, const rectangle_t & frame);
  rectangle_t getTotalFrame(const Shape * const * shapes, std::size_t count);
  void printInfo(std::ostream & output, const Shape * const * shapes, const char * const * names, std::size_t count);
  void scaleAbout(Shape * const * shapes, std::size_t count, const point_t & scalePoint, double factor);
}

#endif
