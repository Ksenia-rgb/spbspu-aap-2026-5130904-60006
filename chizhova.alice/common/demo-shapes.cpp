#include "demo-shapes.hpp"

namespace
{
  constexpr chizhova::rectangle_t sample_rectangle = {4.0, 3.0, {2.0, 1.0}};
  constexpr chizhova::point_t polygon_center = {-2.0, 3.0};
  constexpr double polygon_vertices = 5.0;
  constexpr chizhova::point_t ring_center = {3.0, -2.0};
  constexpr double outer_radius = 3.0;
  constexpr double inner_radius = 1.0;
}

chizhova::DemoShapes::DemoShapes():
  rectangle(sample_rectangle.pos, sample_rectangle.width, sample_rectangle.height),
  regular(polygon_center, polygon_vertices),
  ring(ring_center, outer_radius, inner_radius)
{}
