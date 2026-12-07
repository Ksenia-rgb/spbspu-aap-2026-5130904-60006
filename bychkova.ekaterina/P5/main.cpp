#include <cmath>
#include <cstddef>
#include <iomanip>
#include <iostream>

#include "shape.hpp"
#include "diamond.hpp"
#include "polygon.hpp"
#include "rectangle.hpp"

using namespace bychkova;

namespace {

void printFrameRect(const rectangle_t &frame) {
  std::cout << "frame: { x: " << frame.pos.x << ", y: " << frame.pos.y
            << ", width: " << frame.width << ", height: " << frame.height
            << " }";
}

rectangle_t overallFrameRect(Shape *const *shapes, size_t count) noexcept {
  if (count == 0) {
    return rectangle_t{{0.0f, 0.0f}, 0.0f, 0.0f};
  }

  const rectangle_t first = shapes[0]->getFrameRect();
  float min_x = first.pos.x - first.width / 2.0f;
  float max_x = first.pos.x + first.width / 2.0f;
  float min_y = first.pos.y - first.height / 2.0f;
  float max_y = first.pos.y + first.height / 2.0f;

  for (size_t i = 1; i < count; ++i) {
    const rectangle_t frame = shapes[i]->getFrameRect();
    const float left = frame.pos.x - frame.width / 2.0f;
    const float right = frame.pos.x + frame.width / 2.0f;
    const float bottom = frame.pos.y - frame.height / 2.0f;
    const float top = frame.pos.y + frame.height / 2.0f;

    if (left < min_x) {
      min_x = left;
    }
    if (right > max_x) {
      max_x = right;
    }
    if (bottom < min_y) {
      min_y = bottom;
    }
    if (top > max_y) {
      max_y = top;
    }
  }

  return rectangle_t{{(min_x + max_x) / 2.0f, (min_y + max_y) / 2.0f},
                     max_x - min_x, max_y - min_y};
}

void printShapes(Shape *const *shapes, size_t count) {
  float total_area = 0.0f;

  for (size_t i = 0; i < count; ++i) {
    const Shape &shape = *shapes[i];
    std::cout << "shape " << i + 1 << ": area = " << shape.getArea() << ", ";
    printFrameRect(shape.getFrameRect());
    std::cout << "\n";
    total_area += shape.getArea();
  }

  std::cout << "total area = " << total_area << "\n";
  std::cout << "overall ";
  printFrameRect(overallFrameRect(shapes, count));
  std::cout << "\n";
}

void scaleRelativeTo(Shape &shape, const point_t &point, float coefficient) {
  const rectangle_t before = shape.getFrameRect();
  shape.scale(coefficient);
  const rectangle_t after = shape.getFrameRect();

  const point_t target{
      point.x + (before.pos.x - point.x) * coefficient,
      point.y + (before.pos.y - point.y) * coefficient,
  };
  shape.move(target.x - after.pos.x, target.y - after.pos.y);
}

void scaleAllRelativeTo(Shape *const *shapes, size_t count,
                        const point_t &point, float coefficient) {
  for (size_t i = 0; i < count; ++i) {
    scaleRelativeTo(*shapes[i], point, coefficient);
  }
}

}

int main() {
  Rectangle rect1({5.0f, -0.3f}, 10.0f, 30.0f);
  Rectangle rect2({1.2f, -2.14f}, 5.0f, 12.25f);

  const point_t polygon1_vertices[] = {
      {-2.0f, -1.0f}, {2.0f, -2.0f}, {3.0f, 1.0f}, {-1.0f, 2.0f}};
  const size_t polygon1_count =
      sizeof(polygon1_vertices) / sizeof(polygon1_vertices[0]);
  Polygon polygon1(polygon1_vertices, polygon1_count);

  Polygon polygon2(polygon1);
  polygon2.move(10.0f, 2.0f);

  Diamond diamond1({-4.0f, 3.0f}, 4.0f, 6.0f);
  Diamond diamond2({6.0f, -3.0f}, 8.0f, 3.0f);

  Shape *const shapes[6] = {&rect1, &rect2,   &polygon1,
                            &polygon2, &diamond1, &diamond2};
  const size_t shapes_count = sizeof(shapes) / sizeof(shapes[0]);

  std::cout << std::fixed << std::setprecision(3);
  std::cout << "before scaling:\n";
  printShapes(shapes, shapes_count);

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

  scaleAllRelativeTo(shapes, shapes_count, {x, y}, coefficient);

  std::cout << "after scaling relative to point (" << x << ", " << y << "):\n";
  printShapes(shapes, shapes_count);

  return 0;
}

