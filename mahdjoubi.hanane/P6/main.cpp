#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <utility>
#include <complexquad.hpp>
#include <composite-shape.hpp>
#include <rectangle.hpp>
#include <regular.hpp>
#include <shape-utils.hpp>

namespace
{
  void printComposite(std::ostream & output, const mahdjoubi::CompositeShape & composite)
  {
    for (std::size_t i = 0; i < composite.size(); ++i)
    {
      output << "Shape " << i + 1 << ":\n";
      mahdjoubi::printShape(output, composite.at(i));
    }
    output << "Composite:\n";
    mahdjoubi::printShape(output, composite);
  }
}

int main()
{
  try
  {
    const double width = 4.0;
    const double height = 6.0;
    const mahdjoubi::point_t rectangle_center = {2.0, 3.0};
    const mahdjoubi::Rectangle rectangle(width, height, rectangle_center);

    const mahdjoubi::point_t a = {3.0, 2.0};
    const mahdjoubi::point_t b = {7.0, 8.0};
    const mahdjoubi::point_t c = {3.0, 8.0};
    const mahdjoubi::point_t d = {7.0, 2.0};
    const mahdjoubi::Complexquad complexquad(a, b, c, d);

    const double radius = 3.0;
    const std::size_t vertices = 6;
    const mahdjoubi::point_t regular_center = {-4.0, 1.0};
    const mahdjoubi::Regular regular(regular_center, radius, vertices);

    mahdjoubi::CompositeShape composite;
    composite.add(rectangle);
    composite.add(complexquad);
    composite.add(regular);

    std::cout << "Before scaling:\n";
    printComposite(std::cout, composite);

    mahdjoubi::point_t point = {0.0, 0.0};
    double factor = 0.0;
    std::cout << "Enter scaling point and factor (x y factor):\n";
    if (!(std::cin >> point.x >> point.y >> factor) || factor <= 0.0)
    {
      std::cerr << "Invalid input\n";
      return 1;
    }

    mahdjoubi::scaleAt(composite, point, factor);
    std::cout << "After scaling:\n";
    printComposite(std::cout, composite);

    mahdjoubi::CompositeShape copy(composite);
    const double shift = 10.0;
    copy.move(shift, shift);
    std::cout << "Moved copy:\n";
    mahdjoubi::printShape(std::cout, copy);
    std::cout << "Original:\n";
    mahdjoubi::printShape(std::cout, composite);

    const mahdjoubi::CompositeShape moved(std::move(copy));
    std::cout << "Move-constructed:\n";
    mahdjoubi::printShape(std::cout, moved);
  }
  catch (const std::exception & e)
  {
    std::cerr << e.what() << '\n';
    return 1;
  }

  return 0;
}
