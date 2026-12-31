#include "shape-utils.hpp"
#include <cmath>
#include <ostream>
#include <stdexcept>

mahdjoubi::rectangle_t mahdjoubi::makeFrameRect(const point_t * points, std::size_t size)
{
  if (!points || size == 0)
  {
    throw std::invalid_argument("No points");
  }

  point_t low = points[0];
  point_t high = points[0];
  for (std::size_t i = 1; i < size; ++i)
  {
    low.x = std::fmin(low.x, points[i].x);
    low.y = std::fmin(low.y, points[i].y);
    high.x = std::fmax(high.x, points[i].x);
    high.y = std::fmax(high.y, points[i].y);
  }

  const double half = 0.5;
  const point_t center = {(low.x + high.x) * half, (low.y + high.y) * half};
  return {high.x - low.x, high.y - low.y, center};
}

void mahdjoubi::scaleAt(Shape & shape, const point_t & point, double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Invalid scale factor");
  }

  const point_t before = shape.getFrameRect().pos;
  shape.move(point);
  const point_t after = shape.getFrameRect().pos;
  shape.scale(factor);
  shape.move((before.x - after.x) * factor, (before.y - after.y) * factor);
}

void mahdjoubi::printShape(std::ostream & output, const Shape & shape)
{
  const rectangle_t frame = shape.getFrameRect();
  output << "Area: " << shape.getArea() << '\n';
  output << "Frame width: " << frame.width << '\n';
  output << "Frame height: " << frame.height << '\n';
  output << "Frame center: " << frame.pos.x << ' ' << frame.pos.y << '\n';
}
