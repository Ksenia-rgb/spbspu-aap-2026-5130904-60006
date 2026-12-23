#ifndef SHAPE_UTILITIES_HPP
#define SHAPE_UTILITIES_HPP

#include <cstddef>
#include <iosfwd>
#include "shape.hpp"

namespace chizhova
{
  double getTotalArea(const Shape* const shapes[], std::size_t count);
  rectangle_t getGroupFrame(const Shape* const shapes[], std::size_t count);
  void scaleShapes(Shape* const shapes[], std::size_t count, const point_t& pivot, double factor);
  void printSummary(
      std::ostream& out, const char* title, const Shape* const shapes[], const char* const names[], std::size_t count);
  void runScalingDemo(
      std::istream& input, std::ostream& output, Shape* const shapes[], const char* const names[], std::size_t count);
}

#endif
