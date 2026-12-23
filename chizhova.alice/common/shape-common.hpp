#ifndef SHAPE_COMMON_HPP
#define SHAPE_COMMON_HPP

#include "base-types.hpp"

namespace chizhova
{
  namespace detail
  {
    constexpr double pi = 3.14159265358979323846;

    void validatePoint(const point_t& point);
    void validatePositive(double value, const char* message);
    double finiteResult(double value);
    double scaledLength(double length, double factor);
  }
}

#endif
