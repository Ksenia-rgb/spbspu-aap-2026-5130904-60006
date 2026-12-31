#include <iostream>
#include <stdexcept>
#include <shapes/rectangle.hpp>
#include <shapes/complexquad.hpp>

namespace
{
  void printShape(const mahdjoubi::Shape & shape)
  {
    mahdjoubi::rectangle_t frame = shape.getFrameRect();

    std::cout << "Area: " << shape.getArea() << '\n';
    std::cout << "Frame width: " << frame.width << '\n';
    std::cout << "Frame height: " << frame.height << '\n';
    std::cout << "Center: " << frame.pos.x
              << " " << frame.pos.y << '\n';
  }

  void scaleShape(mahdjoubi::Shape & shape,
      const mahdjoubi::point_t & point, double factor)
  {
    mahdjoubi::rectangle_t frame = shape.getFrameRect();

    mahdjoubi::point_t center = frame.pos;

    shape.scale(factor);

    center.x = point.x + (center.x - point.x) * factor;
    center.y = point.y + (center.y - point.y) * factor;

    shape.move(center);
  }
}

int main()
{
  try
  {
    mahdjoubi::Rectangle rectangle(4.0, 6.0, {2.0, 3.0});

    mahdjoubi::Complexquad complexquad({5.0, 5.0}, 4.0, 6.0);

    mahdjoubi::Shape * shapes[] = {
      &rectangle,
      &complexquad
    };

    const size_t count = sizeof(shapes) / sizeof(shapes[0]);

    std::cout << "Before scaling:\n";

    for (size_t i = 0; i < count; ++i)
    {
      printShape(*shapes[i]);
    }

    mahdjoubi::point_t point = {};
    double factor = 0.0;

    std::cout << "Enter scaling point (x y):\n";

    if (!(std::cin >> point.x >> point.y))
    {
      std::cerr << "Invalid point\n";
      return 1;
    }

    std::cout << "Enter scaling factor:\n";

    if (!(std::cin >> factor) || factor <= 0.0)
    {
      std::cerr << "Invalid scaling factor\n";
      return 1;
    }

    for (size_t i = 0; i < count; ++i)
    {
      scaleShape(*shapes[i], point, factor);
    }

    std::cout << "After scaling:\n";

    for (size_t i = 0; i < count; ++i)
    {
      printShape(*shapes[i]);
    }
  }
  catch (const std::exception & e)
  {
    std::cerr << e.what() << '\n';
    return 1;
  }

  return 0;
}
