#ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP

#include <cstddef>
#include <iosfwd>

#include "base-types.hpp"
#include "shape.hpp"

namespace proskuryakov
{
  namespace utils 
  {
    void scaleShape(Shape& shape, const point_t& p, double k);
    void scaleAll(Shape* const* shapes, std::size_t size, const point_t& p, double k);
    void printFrame(std::ostream& out, const rectangle_t& rect);
    rectangle_t getTotalFrame(const Shape* const* shapes, std::size_t size);
    void printShapes(std::ostream& out, const Shape* const* shapes, std::size_t size);
  }
}

#endif
