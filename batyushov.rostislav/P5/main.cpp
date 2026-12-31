#include <algorithm>
#include <cstddef>
#include <iostream>
#include <memory>
#include <stdexcept>

#include "../common/base-types.hpp"
#include "../common/shape.hpp"
#include "../common/rectangle.hpp"
#include "../common/xquare.hpp"
#include "../common/bubble.hpp"

namespace batyushov
{
  const int invalidInputCode = 1;
  const int internalErrorCode = 2;

  static void printFrame(const rectangle_t & frame)
  {
    std::cout << "рамка: ширина=" << frame.width << " высота=" << frame.height;
    std::cout << " центр=(" << frame.pos.x << ", " << frame.pos.y << ")\n";
  }

  static rectangle_t getTotalFrame(const std::unique_ptr< Shape > * shapes, std::size_t count)
  {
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

  static void printInfo(const std::unique_ptr< Shape > * shapes, const char * const * names, std::size_t count)
  {
    double total_area = 0.0;
    for (std::size_t i = 0; i < count; ++i)
    {
      const double area = shapes[i]->getArea();
      total_area += area;
      std::cout << names[i] << ": площадь=" << area << ", ";
      printFrame(shapes[i]->getFrameRect());
    }
    std::cout << "суммарная площадь: " << total_area << "\n";
    std::cout << "общая ";
    printFrame(getTotalFrame(shapes, count));
  }

  static void scaleAbout(
      const std::unique_ptr< Shape > * shapes, std::size_t count, const point_t & scale_point, double factor)
  {
    if (factor <= 0.0)
    {
      throw std::invalid_argument("коэффициент масштабирования должен быть положительным");
    }
    for (std::size_t i = 0; i < count; ++i)
    {
      const point_t before = shapes[i]->getFrameRect().pos;
      shapes[i]->move(scale_point);
      const point_t after = shapes[i]->getFrameRect().pos;
      const double shiftX = before.x - after.x;
      const double shiftY = before.y - after.y;
      shapes[i]->scale(factor);
      shapes[i]->move(shiftX * factor, shiftY * factor);
    }
  }
}

int main()
{
  using namespace batyushov;
  const std::size_t shapeCount = 3;
  const char * const names[shapeCount] = {"Rectangle", "Xquare", "Bubble"};
  std::unique_ptr< Shape > shapes[shapeCount] = {};

  const point_t rectanglePos = {1.0, 2.0};
  const double rectangleWidth = 4.0;
  const double rectangleHeight = 2.0;
  const point_t xquarePos = {-3.0, 0.0};
  const double xquareSide = 2.0;
  const point_t bubblePos = {5.0, 5.0};
  const point_t bubbleCircleCenter = {5.5, 5.0};
  const double bubbleRadius = 2.0;

  try
  {
    shapes[0] = std::make_unique< Rectangle >(rectanglePos, rectangleWidth, rectangleHeight);
    shapes[1] = std::make_unique< Xquare >(xquarePos, xquareSide);
    shapes[2] = std::make_unique< Bubble >(bubblePos, bubbleCircleCenter, bubbleRadius);
  }
  catch (const std::exception & error)
  {
    std::cerr << "Ошибка: " << error.what() << "\n";
    return internalErrorCode;
  }

  std::cout << "До масштабирования:\n";
  printInfo(shapes, names, shapeCount);

  point_t scale_point = {0.0, 0.0};
  double factor = 0.0;
  std::cin >> scale_point.x >> scale_point.y >> factor;
  if (std::cin.fail())
  {
    std::cerr << "Ошибка: некорректный ввод\n";
    return invalidInputCode;
  }

  try
  {
    scaleAbout(shapes, shapeCount, scale_point, factor);
  }
  catch (const std::exception & error)
  {
    std::cerr << "Ошибка: " << error.what() << "\n";
    return invalidInputCode;
  }

  std::cout << "После масштабирования:\n";
  printInfo(shapes, names, shapeCount);
  return 0;
}
