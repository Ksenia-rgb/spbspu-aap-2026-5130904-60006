#ifndef DEMO_HPP
#define DEMO_HPP

#include <cstddef>
#include "rectangle.hpp"
#include "rubber.hpp"
#include "concave.hpp"

namespace zorin {
  struct DemoFigures {
    static constexpr double outerX = 5.0;
    static constexpr double innerX = 6.0;
    Rectangle rect{{0, 0}, 4, 2};
    Rubber rubber{{outerX, 0}, 3, {innerX, 0}, 1};
    Concave concave{{0, 0}, {4, 0}, {1, 1}, {0, 4}};
  };

  int runDemo(Shape * const * shapes, size_t n);
}

#endif
