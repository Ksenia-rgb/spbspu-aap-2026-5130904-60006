#include "shape-utils.hpp"

#include <algorithm>
#include <ostream>
#include <stdexcept>
#include "shape.hpp"

void batyushov::printFrame(std::ostream & output, const rectangle_t & frame)
{
  output << "рамка: ширина=" << frame.width << " высота=" << frame.height;
  output << " центр=(" << frame.pos.x << ", " << frame.pos.y << ")\n";
}

batyushov::rectangle_t batyushov::getTotalFrame(const Shape * const * shapes, std::size_t count)
{
  if (count == 0)
  {
    throw std::invalid_argument("нет фигур для построения рамки");
  }
  const double half = 0.5;
  rectangle_t frame = shapes[0]->getFrameRect();
  double left = frame.pos.x - frame.width * half;
  double right = frame.pos.x + frame.width * half;
  double bottom = frame.pos.y - frame.height * half;
  double top = frame.pos.y + frame.height * half;
  for (std::size_t i = 1; i < count; ++i)
  {
    frame = shapes[i]->getFrameRect();
    left = std::min(left, frame.pos.x - frame.width * half);
    right = std::max(right, frame.pos.x + frame.width * half);
    bottom = std::min(bottom, frame.pos.y - frame.height * half);
    top = std::max(top, frame.pos.y + frame.height * half);
  }
  const point_t center = {(left + right) * half, (bottom + top) * half};
  return {right - left, top - bottom, center};
}

void batyushov::printInfo(std::ostream & output, const Shape * const * shapes, const char * const * names,
    std::size_t count)
{
  double totalArea = 0.0;
  for (std::size_t i = 0; i < count; ++i)
  {
    const double area = shapes[i]->getArea();
    totalArea += area;
    output << names[i] << ": площадь=" << area << ", ";
    printFrame(output, shapes[i]->getFrameRect());
  }
  output << "суммарная площадь: " << totalArea << "\n";
  output << "общая ";
  printFrame(output, getTotalFrame(shapes, count));
}

void batyushov::scaleAbout(Shape * const * shapes, std::size_t count, const point_t & scalePoint, double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("коэффициент масштабирования должен быть положительным");
  }
  for (std::size_t i = 0; i < count; ++i)
  {
    const point_t before = shapes[i]->getFrameRect().pos;
    shapes[i]->move(scalePoint);
    const point_t after = shapes[i]->getFrameRect().pos;
    const double shiftX = before.x - after.x;
    const double shiftY = before.y - after.y;
    shapes[i]->scale(factor);
    shapes[i]->move(shiftX * factor, shiftY * factor);
  }
}
