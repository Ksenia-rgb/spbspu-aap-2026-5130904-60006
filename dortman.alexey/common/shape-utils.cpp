#include "shape-utils.hpp"
#include <ostream>
#include <stdexcept>

namespace dortman
{
  void scaleShapeAroundPoint(Shape & shape, const point_t & anchor, double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("Коэффициент масштабирования должен быть положительным");
    }

    const point_t old_center = shape.getFrameRect().pos;
    const double dx = anchor.x - old_center.x;
    const double dy = anchor.y - old_center.y;

    shape.move(anchor);
    shape.scale(k);
    shape.move(-dx * k, -dy * k);
  }

  void scaleAll(Shape * const * shapes, size_t count, const point_t & anchor, double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("Коэффициент масштабирования должен быть положительным");
    }

    for (size_t i = 0; i < count; ++i)
    {
      scaleShapeAroundPoint(*shapes[i], anchor, k);
    }
  }

  double getTotalArea(const Shape * const * shapes, size_t count)
  {
    double total = 0.0;
    for (size_t i = 0; i < count; ++i)
    {
      total += shapes[i]->getArea();
    }
    return total;
  }

  rectangle_t getTotalFrameRect(const Shape * const * shapes, size_t count)
  {
    if (count == 0)
    {
      return {0.0, 0.0, {0.0, 0.0}};
    }

    const double half = 0.5;
    const rectangle_t first = shapes[0]->getFrameRect();
    double min_x = first.pos.x - first.width * half;
    double max_x = first.pos.x + first.width * half;
    double min_y = first.pos.y - first.height * half;
    double max_y = first.pos.y + first.height * half;

    for (size_t i = 1; i < count; ++i)
    {
      const rectangle_t rect = shapes[i]->getFrameRect();
      const double left = rect.pos.x - rect.width * half;
      const double right = rect.pos.x + rect.width * half;
      const double bottom = rect.pos.y - rect.height * half;
      const double top = rect.pos.y + rect.height * half;

      if (left < min_x)
      {
        min_x = left;
      }
      if (right > max_x)
      {
        max_x = right;
      }
      if (bottom < min_y)
      {
        min_y = bottom;
      }
      if (top > max_y)
      {
        max_y = top;
      }
    }

    const double total_width = max_x - min_x;
    const double total_height = max_y - min_y;
    const point_t center = {min_x + total_width * half, min_y + total_height * half};
    return {total_width, total_height, center};
  }

  void printRect(std::ostream & out, const rectangle_t & rect)
  {
    out << "центр=(" << rect.pos.x << ", " << rect.pos.y << "), "
        << "ширина=" << rect.width << ", высота=" << rect.height;
  }

  void printReport(std::ostream & out, const Shape * const * shapes, size_t count)
  {
    for (size_t i = 0; i < count; ++i)
    {
      out << "Фигура #" << (i + 1) << ": площадь=" << shapes[i]->getArea() << ", рамка=[";
      printRect(out, shapes[i]->getFrameRect());
      out << "]\n";
    }

    out << "Суммарная площадь: " << getTotalArea(shapes, count) << "\n";
    out << "Общий ограничивающий прямоугольник: [";
    printRect(out, getTotalFrameRect(shapes, count));
    out << "]\n";
  }

  void clearShapes(Shape ** shapes, size_t count) noexcept
  {
    for (size_t i = 0; i < count; ++i)
    {
      delete shapes[i];
    }
  }
}

