#ifndef DEMO_SHAPES_HPP
#define DEMO_SHAPES_HPP

#include "shapes/rectangle.hpp"
#include "shapes/regular.hpp"
#include "shapes/ring.hpp"

namespace chizhova
{
  struct DemoShapes
  {
    DemoShapes();
    Rectangle rectangle;
    Regular regular;
    Ring ring;
  };
}

#endif
