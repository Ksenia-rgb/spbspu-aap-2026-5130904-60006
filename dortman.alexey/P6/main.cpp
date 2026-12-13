#include <iostream>
#include <stdexcept>
#include <cmath>
#include "../common/rectangle.hpp"
#include "../common/diamond.hpp"
#include "../common/ring.hpp"
#include "../common/shape-utils.hpp"
#include "composite-shape.hpp"

int main()
{
  dortman::CompositeShape shapes;

  try
  {
    shapes.append(dortman::Rectangle({2.0, 3.0}, 4.0, 6.0));
    shapes.append(dortman::Rectangle(5.0, 2.0));
    shapes.append(dortman::Diamond({-1.0, 4.0}, 6.0, 8.0));
    shapes.append(dortman::Diamond(4.0, 10.0));
    shapes.append(dortman::Ring({3.0, -2.0}, 5.0, 2.0));
    shapes.append(dortman::Ring(4.0, 1.0));

    std::cout << "--- До масштабирования ---\n";
    dortman::printReport(std::cout, shapes.data(), shapes.size());

    dortman::point_t anchor = {0.0, 0.0};
    double scale_factor = 0.0;

    if (!(std::cin >> anchor.x >> anchor.y >> scale_factor) || !std::isfinite(anchor.x) || !std::isfinite(anchor.y)
        || !std::isfinite(scale_factor))
    {
      std::cerr << "Некорректный ввод параметров масштабирования\n";
      return 1;
    }

    if (scale_factor <= 0.0)
    {
      std::cerr << "Коэффициент масштабирования должен быть положительным\n";
      return 1;
    }

    dortman::scaleAll(shapes.data(), shapes.size(), anchor, scale_factor);

    std::cout << "\n--- После масштабирования ---\n";
    dortman::printReport(std::cout, shapes.data(), shapes.size());
  }
  catch (const std::exception & e)
  {
    std::cerr << "Ошибка: " << e.what() << "\n";
    return 1;
  }

  return 0;
}
