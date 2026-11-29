#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>

#include "../common/base-types.hpp"
#include "../common/bubble.hpp"
#include "../common/diamond.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape.hpp"

namespace proskuryakov
{
  const int err_invalid_data = 1;

  void scaleShape(Shape& shape, const point_t& p, double k)
  {
    const point_t before = shape.getFrameRect().pos;
    shape.move(p);
    const point_t after = shape.getFrameRect().pos;
    shape.scale(k);
    shape.move((before.x - after.x) * k, (before.y - after.y) * k);
  }

  void scaleAll(Shape* const* shapes, std::size_t size, const point_t& p, double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }
    for (std::size_t i = 0; i < size; ++i)
    {
      scaleShape(*shapes[i], p, k);
    }
  }

  rectangle_t getTotalFrame(Shape* const* shapes, std::size_t size)
  {
    if (size == 0)
    {
      return {0.0, 0.0, {0.0, 0.0}};
    }
    rectangle_t frame = shapes[0]->getFrameRect();
    double left = frame.pos.x - frame.width / 2.0;
    double right = frame.pos.x + frame.width / 2.0;
    double bottom = frame.pos.y - frame.height / 2.0;
    double top = frame.pos.y + frame.height / 2.0;
    for (std::size_t i = 1; i < size; ++i)
    {
      frame = shapes[i]->getFrameRect();
      left = std::min(left, frame.pos.x - frame.width / 2.0);
      right = std::max(right, frame.pos.x + frame.width / 2.0);
      bottom = std::min(bottom, frame.pos.y - frame.height / 2.0);
      top = std::max(top, frame.pos.y + frame.height / 2.0);
    }
    return {right - left, top - bottom, {(left + right) / 2.0, (bottom + top) / 2.0}};
  }

  void printFrame(std::ostream& out, const rectangle_t& frame)
  {
    out << "width = " << frame.width << ", height = " << frame.height;
    out << ", center = (" << frame.pos.x << ", " << frame.pos.y << ")\n";
  }

  void printShapes(std::ostream& out, const char* const* names, Shape* const* shapes, std::size_t size)
  {
    double total_area = 0.0;
    for (std::size_t i = 0; i < size; ++i)
    {
      const double area = shapes[i]->getArea();
      total_area += area;
      out << names[i] << ": area = " << area << '\n';
      out << "  frame: ";
      printFrame(out, shapes[i]->getFrameRect());
    }
    out << "Total area = " << total_area << '\n';
    out << "Total frame: ";
    printFrame(out, getTotalFrame(shapes, size));
  }
}

int main()
{
  try
  {
    proskuryakov::Rectangle rectangle({0.0, 0.0}, 4.0, 2.0);
    proskuryakov::Diamond diamond({5.0, 5.0}, 6.0, 4.0);
    proskuryakov::Bubble bubble({-3.0, 2.0}, 3.0, {-2.0, 3.0});

    const char* names[] = {"Rectangle", "Diamond", "Bubble"};
    proskuryakov::Shape* shapes[] = {&rectangle, &diamond, &bubble};
    const std::size_t size = sizeof(shapes) / sizeof(shapes[0]);

    std::cout << "Before scaling:\n";
    proskuryakov::printShapes(std::cout, names, shapes, size);

    proskuryakov::point_t p = {0.0, 0.0};
    double k = 0.0;
    std::cout << "Enter scaling point (x y) and scale factor k: ";
    if (!(std::cin >> p.x >> p.y >> k))
    {
      std::cerr << "Invalid input!\n";
      return proskuryakov::err_invalid_data;
    }

    proskuryakov::scaleAll(shapes, size, p, k);

    std::cout << "After scaling:\n";
    proskuryakov::printShapes(std::cout, names, shapes, size);
  }
  catch (const std::invalid_argument& e)
  {
    std::cerr << "Error: " << e.what() << '\n';
    return proskuryakov::err_invalid_data;
  }
  return 0;
}
