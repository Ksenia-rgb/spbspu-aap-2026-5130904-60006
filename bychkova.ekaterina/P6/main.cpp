#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <stdexcept>

#include "base-types.hpp"
#include "composite-shape.hpp"
#include "diamond.hpp"
#include "polygon.hpp"
#include "rectangle.hpp"
#include "shape.hpp"

namespace {

void printFrameRect(const bychkova::rectangle_t& frame)
{
  std::cout << "frame: { x: " << frame.pos.x << ", y: " << frame.pos.y
            << ", width: " << frame.width << ", height: " << frame.height
            << " }";
}

bychkova::rectangle_t overallFrameRect(const bychkova::CompositeShape& shapes) noexcept
{
  if (shapes.empty()) {
    return bychkova::rectangle_t{{0.0f, 0.0f}, 0.0f, 0.0f};
  }

  const bychkova::rectangle_t first = shapes.first().getFrameRect();
  float min_x = first.pos.x - first.width / 2.0f;
  float max_x = first.pos.x + first.width / 2.0f;
  float min_y = first.pos.y - first.height / 2.0f;
  float max_y = first.pos.y + first.height / 2.0f;

  for (std::size_t i = 1; i < shapes.size(); ++i) {
    const bychkova::rectangle_t frame = shapes.get(i).getFrameRect();
    min_x = std::min(min_x, frame.pos.x - frame.width / 2.0f);
    max_x = std::max(max_x, frame.pos.x + frame.width / 2.0f);
    min_y = std::min(min_y, frame.pos.y - frame.height / 2.0f);
    max_y = std::max(max_y, frame.pos.y + frame.height / 2.0f);
  }

  return bychkova::rectangle_t{{(min_x + max_x) / 2.0f, (min_y + max_y) / 2.0f},
                               max_x - min_x, max_y - min_y};
}

void printShapes(const bychkova::CompositeShape& shapes)
{
  float total_area = 0.0f;
  for (std::size_t i = 0; i < shapes.size(); ++i) {
    const bychkova::Shape& shape = shapes.get(i);
    const float area = shape.getArea();
    total_area += area;

    std::cout << "shape[" << i << "]: area = " << area << ", ";
    printFrameRect(shape.getFrameRect());
    std::cout << '\n';
  }

  std::cout << "total area = " << total_area << '\n';
  std::cout << "overall ";
  printFrameRect(overallFrameRect(shapes));
  std::cout << '\n';
}

void scaleAllRelativeTo(bychkova::CompositeShape& shapes, bychkova::point_t center, float coefficient)
{
  if (!(coefficient > 0.0f)) {
    throw std::invalid_argument("Scale coefficient must be positive");
  }
  for (std::size_t i = 0; i < shapes.size(); ++i) {
    bychkova::Shape& shape = shapes.get(i);
    const bychkova::point_t pos = shape.getFrameRect().pos;
    shape.move(center);
    shape.scale(coefficient);
    const float dx = (pos.x - center.x) * coefficient;
    const float dy = (pos.y - center.y) * coefficient;
    shape.move(dx, dy);
  }
}

}

int main()
{
  const bychkova::Rectangle rect1({0.0f, 0.0f}, 4.0f, 2.0f);
  const bychkova::Rectangle rect2({5.0f, 4.0f}, 2.0f, 6.0f);

  const bychkova::point_t polygon1_vertices[] = {{0.0f, 0.0f}, {4.0f, 0.0f}, {0.0f, 3.0f}};
  const std::size_t polygon1_count = sizeof(polygon1_vertices) / sizeof(polygon1_vertices[0]);
  const bychkova::Polygon polygon1(polygon1_vertices, polygon1_count);

  bychkova::Polygon polygon2(polygon1);
  polygon2.move(10.0f, 2.0f);

  const bychkova::Diamond diamond1({-4.0f, 3.0f}, 4.0f, 6.0f);
  const bychkova::Diamond diamond2({6.0f, -3.0f}, 8.0f, 3.0f);

  bychkova::CompositeShape shapes;
  shapes.append(&rect1);
  shapes.append(&rect2);
  shapes.preappend(&polygon1);
  shapes.add(2, &polygon2);
  shapes.append(&diamond1);
  shapes.append(&diamond2);

  const int precision = 3;
  std::cout << std::fixed << std::setprecision(precision);
  std::cout << "before scaling:\n";
  printShapes(shapes);

  float x = 0.0f;
  float y = 0.0f;
  float coefficient = 0.0f;

  std::cout << "enter point x, point y and scale coefficient: ";
  if (!(std::cin >> x >> y >> coefficient)) {
    std::cerr << "error: invalid input\n";
    return 1;
  }
  if (!std::isfinite(x) || !std::isfinite(y)) {
    std::cerr << "error: point coordinates must be finite\n";
    return 1;
  }
  if (!(coefficient > 0.0f) || !std::isfinite(coefficient)) {
    std::cerr << "error: scale coefficient must be positive and finite\n";
    return 1;
  }

  try {
    scaleAllRelativeTo(shapes, {x, y}, coefficient);
  } catch (const std::invalid_argument& err) {
    std::cerr << "error: " << err.what() << '\n';
    return 1;
  }

  std::cout << "after scaling relative to point (" << x << ", " << y << "):\n";
  printShapes(shapes);

  return 0;
}
