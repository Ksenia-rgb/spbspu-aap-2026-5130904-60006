#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <complexquad.hpp>
#include <rectangle.hpp>
#include <shape-utils.hpp>

int main()
{
  try
  {
    const double width = 4.0;
    const double height = 6.0;
    const mahdjoubi::point_t rectangle_center = {2.0, 3.0};
    mahdjoubi::Rectangle rectangle(width, height, rectangle_center);

    const mahdjoubi::point_t a = {3.0, 2.0};
    const mahdjoubi::point_t b = {7.0, 8.0};
    const mahdjoubi::point_t c = {3.0, 8.0};
    const mahdjoubi::point_t d = {7.0, 2.0};
    mahdjoubi::Complexquad complexquad(a, b, c, d);

    mahdjoubi::Shape * const shapes[] = {&rectangle, &complexquad};
    const std::size_t count = sizeof(shapes) / sizeof(shapes[0]);

    std::cout << "Before scaling:\n";
    for (std::size_t i = 0; i < count; ++i)
    {
      mahdjoubi::printShape(std::cout, *shapes[i]);
    }

    mahdjoubi::point_t point = {0.0, 0.0};
    double factor = 0.0;
    std::cout << "Enter scaling point and factor (x y factor):\n";
    if (!(std::cin >> point.x >> point.y >> factor) || factor <= 0.0)
    {
      std::cerr << "Invalid input\n";
      return 1;
    }

    std::cout << "After scaling:\n";
    for (std::size_t i = 0; i < count; ++i)
    {
      mahdjoubi::scaleAt(*shapes[i], point, factor);
      mahdjoubi::printShape(std::cout, *shapes[i]);
    }
  }
  catch (const std::exception & e)
  {
    std::cerr << e.what() << '\n';
    return 1;
  }

  return 0;
}
