#include <iostream>
#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include "../common/shape.hpp"
#include "../common/rectangle.hpp"
#include "../common/ellipse.hpp"
#include "../common/triangle.hpp"

using namespace sherbakov;

rectangle_t getOverallFrameRect(Shape** shapes, size_t count)
{
  rectangle_t overall = shapes[0]->getFrameRect();
  for (size_t i = 1; i < count; ++i)
  {
    rectangle_t r = shapes[i]->getFrameRect();
    double minX = std::min(overall.pos.x - overall.width / 2, r.pos.x - r.width / 2);
    double maxX = std::max(overall.pos.x + overall.width / 2, r.pos.x + r.width / 2);
    double minY = std::min(overall.pos.y - overall.height / 2, r.pos.y - r.height / 2);
    double maxY = std::max(overall.pos.y + overall.height / 2, r.pos.y + r.height / 2);

    overall.width = maxX - minX;
    overall.height = maxY - minY;
    overall.pos = {(minX + maxX) / 2.0, (minY + maxY) / 2.0};
  }
  return overall;
}

void scaleShapes(Shape** shapes, size_t count, const point_t& pivot, double k)
{
  for (size_t i = 0; i < count; ++i)
  {
    rectangle_t rect = shapes[i]->getFrameRect();
    point_t newCenter;
    newCenter.x = pivot.x + (rect.pos.x - pivot.x) * k;
    newCenter.y = pivot.y + (rect.pos.y - pivot.y) * k;
    shapes[i]->move(newCenter);
    shapes[i]->scale(k);
  }
}

void printShapesInfo(Shape** shapes, size_t count)
{
  double totalArea = 0;
  for (size_t i = 0; i < count; ++i)
  {
    rectangle_t rect = shapes[i]->getFrameRect();
    std::cout << "Shape " << i + 1 << ":" << std::endl
              << "Area: " << shapes[i]->getArea() << std::endl
              << "Bounding Box: width = " << rect.width << ",height = " << rect.height << ",center = (" << rect.pos.x
              << ", " << rect.pos.y << ")" << std::endl;
    totalArea += shapes[i]->getArea();
  }
  std::cout << "Total area: " << totalArea << std::endl;

  rectangle_t overall = getOverallFrameRect(shapes, count);
  std::cout << "Overall Bounding Box:" << std::endl
            << "Width: " << overall.width << std::endl
            << "Height: " << overall.height << std::endl
            << "Center: (" << overall.pos.x << ", " << overall.pos.y << ")" << std::endl
            << std::endl;
}

int main()
{
  const size_t count = 3;
  Shape* shapes[count] = {nullptr};

  try
  {
    shapes[0] = new Rectangle(4.0, 2.0, {0.0, 0.0});
    shapes[1] = new Ellipse(3.0, 1.5, {5.0, 5.0});
    shapes[2] = new Triangle({0.0, 0.0}, {4.0, 0.0}, {0.0, 3.0});
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error creating shapes: " << e.what() << std::endl;
    for (size_t i = 0; i < count; ++i)
    {
      delete shapes[i];
    }
    return 1;
  }

  std::cout << "Before scaling:" << std::endl;
  printShapesInfo(shapes, count);

  point_t pivot;
  double k;
  std::cout << "Enter pivot point (x y) and scale factor (k > 0): ";

  if (!(std::cin >> pivot.x >> pivot.y >> k))
  {
    std::cerr << "Error: Invalid input format." << std::endl;
    for (size_t i = 0; i < count; ++i)
    {
      delete shapes[i];
    }
    return 1;
  }

  if (k <= 0)
  {
    std::cerr << "Error: Scale factor must be positive." << std::endl;
    for (size_t i = 0; i < count; ++i)
    {
      delete shapes[i];
    }
    return 1;
  }

  try
  {
    scaleShapes(shapes, count, pivot, k);
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error scaling shapes: " << e.what() << std::endl;
    for (size_t i = 0; i < count; ++i)
    {
      delete shapes[i];
    }
    return 1;
  }

  std::cout << "After scaling:" << std::endl;
  printShapesInfo(shapes, count);

  for (size_t i = 0; i < count; ++i)
  {
    delete shapes[i];
  }

  return 0;
}
