#include <cstddef>
#include <iostream>
#include <memory>
#include <stdexcept>

#include "../common/base-types.hpp"
#include "../common/shape.hpp"
#include "../common/rectangle.hpp"
#include "../common/xquare.hpp"
#include "../common/bubble.hpp"
#include "../common/shape-utils.hpp"
#include "../common/composite-shape.hpp"

namespace batyushov
{
  const int invalidInputCode = 1;
  const int internalErrorCode = 2;
}

int main()
{
  using namespace batyushov;
  const std::size_t shapeCount = 3;
  CompositeShape composite;

  try
  {
    const point_t rectanglePos = {1.0, 2.0};
    const double rectangleWidth = 4.0;
    const double rectangleHeight = 2.0;
    const point_t xquarePos = {-3.0, 0.0};
    const double xquareSide = 2.0;
    const point_t bubblePos = {5.0, 5.0};
    const point_t bubbleCircleCenter = {5.5, 5.0};
    const double bubbleRadius = 2.0;

    composite.append(std::make_unique< Rectangle >(rectanglePos, rectangleWidth, rectangleHeight));
    composite.append(std::make_unique< Bubble >(bubblePos, bubbleCircleCenter, bubbleRadius));
    const std::size_t xquareIndex = 1;
    composite.add(xquareIndex, std::make_unique< Xquare >(xquarePos, xquareSide));
  }
  catch (const std::exception & error)
  {
    std::cerr << "Ошибка: " << error.what() << "\n";
    return internalErrorCode;
  }

  Shape * views[shapeCount] = {};
  for (std::size_t i = 0; i < shapeCount; ++i)
  {
    views[i] = &composite[i];
  }
  const char * const names[shapeCount] = {"Rectangle", "Xquare", "Bubble"};

  std::cout << "До масштабирования:\n";
  printInfo(std::cout, views, names, shapeCount);

  point_t scalePoint = {0.0, 0.0};
  double factor = 0.0;
  std::cin >> scalePoint.x >> scalePoint.y >> factor;
  if (std::cin.fail())
  {
    std::cerr << "Ошибка: некорректный ввод\n";
    return invalidInputCode;
  }

  try
  {
    scaleAbout(views, shapeCount, scalePoint, factor);
  }
  catch (const std::exception & error)
  {
    std::cerr << "Ошибка: " << error.what() << "\n";
    return invalidInputCode;
  }

  std::cout << "После масштабирования:\n";
  printInfo(std::cout, views, names, shapeCount);
  return 0;
}
