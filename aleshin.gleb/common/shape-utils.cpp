#include "shape-utils.hpp"
#include <stdexcept>

double aleshin::getTotalArea(const Shape * const * const shapes, const std::size_t n)
{
  double sum = 0.0;
  for (std::size_t i = 0; i < n; ++i)
  {
    sum += shapes[i]->getArea();
  }
  return sum;
}

aleshin::rectangle_t aleshin::getTotalFrameRect(const Shape * const * const shapes, const std::size_t n)
{
  if (n == 0)
  {
    return rectangle_t{0.0, 0.0, point_t{0.0, 0.0}};
  }
  const rectangle_t first = shapes[0]->getFrameRect();
  double min_x = first.pos.x - first.width / 2.0;
  double max_x = first.pos.x + first.width / 2.0;
  double min_y = first.pos.y - first.height / 2.0;
  double max_y = first.pos.y + first.height / 2.0;
  for (std::size_t i = 1; i < n; ++i)
  {
    const rectangle_t f = shapes[i]->getFrameRect();
    const double left = f.pos.x - f.width / 2.0;
    const double right = f.pos.x + f.width / 2.0;
    const double bottom = f.pos.y - f.height / 2.0;
    const double top = f.pos.y + f.height / 2.0;
    min_x = left < min_x ? left : min_x;
    max_x = right > max_x ? right : max_x;
    min_y = bottom < min_y ? bottom : min_y;
    max_y = top > max_y ? top : max_y;
  }
  return rectangle_t{max_x - min_x, max_y - min_y,
      point_t{(min_x + max_x) / 2.0, (min_y + max_y) / 2.0}};
}

void aleshin::scaleAbout(Shape & shape, const point_t p, const double k)
{
  if (k <= 0.0)
  {
    throw std::invalid_argument("scale coefficient must be positive");
  }
  const point_t center = shape.getFrameRect().pos;
  shape.move(p);
  shape.scale(k);
  shape.move((center.x - p.x) * k, (center.y - p.y) * k);
}

void aleshin::scaleAll(Shape * const * const shapes, const std::size_t n,
    const point_t p, const double k)
{
  if (k <= 0.0)
  {
    throw std::invalid_argument("scale coefficient must be positive");
  }
  for (std::size_t i = 0; i < n; ++i)
  {
    scaleAbout(*shapes[i], p, k);
  }
}
