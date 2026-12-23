#include "shape-utilities.hpp"
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <istream>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include "shape-common.hpp"

namespace
{
  struct Bounds
  {
    double left;
    double right;
    double bottom;
    double top;
  };

  Bounds getBounds(const chizhova::rectangle_t& frame)
  {
    const double half_width = frame.width / 2.0;
    const double half_height = frame.height / 2.0;
    return {chizhova::detail::finiteResult(frame.pos.x - half_width),
        chizhova::detail::finiteResult(frame.pos.x + half_width),
        chizhova::detail::finiteResult(frame.pos.y - half_height),
        chizhova::detail::finiteResult(frame.pos.y + half_height)};
  }

  void printFrame(std::ostream& out, const chizhova::rectangle_t& frame)
  {
    out << "frame center = (" << frame.pos.x << ", " << frame.pos.y << "), width = " << frame.width
        << ", height = " << frame.height << '\n';
  }

  chizhova::point_t getCenter(chizhova::Shape& shape)
  {
    const chizhova::point_t frame_center = shape.getFrameRect().pos;

    shape.move({0.0, 0.0});
    const chizhova::point_t offset = shape.getFrameRect().pos;
    const chizhova::point_t center = {frame_center.x - offset.x, frame_center.y - offset.y};
    shape.move(center);
    return center;
  }

  double scaledCoordinate(double value, double pivot, double factor)
  {
    if (factor < 1.0)
    {
      return std::fma(factor, value, (1.0 - factor) * pivot);
    }
    return chizhova::detail::finiteResult(std::fma(factor - 1.0, value - pivot, value));
  }

  double readNumber(std::istream& input)
  {
    std::string token;
    if (!(input >> token))
    {
      throw std::invalid_argument("Enter two coordinates and a positive scale factor.");
    }
    std::istringstream number_input(token);
    double value = 0.0;
    if (!(number_input >> value) || !number_input.eof())
    {
      throw std::invalid_argument("Invalid numeric input.");
    }
    return value;
  }
}

void chizhova::detail::validatePoint(const point_t& point)
{
  if (!std::isfinite(point.x) || !std::isfinite(point.y))
  {
    throw std::invalid_argument("Coordinates must be finite.");
  }
}

void chizhova::detail::validatePositive(double value, const char* message)
{
  if (!std::isfinite(value) || value <= 0.0)
  {
    throw std::invalid_argument(message);
  }
}

double chizhova::detail::finiteResult(double value)
{
  if (!std::isfinite(value))
  {
    throw std::overflow_error("The result is outside the double range.");
  }
  return value;
}

double chizhova::detail::scaledLength(double length, double factor)
{
  const double result = finiteResult(length * factor);
  if (result == 0.0)
  {
    throw std::underflow_error("The scaled length rounds to zero.");
  }
  return result;
}

double chizhova::getTotalArea(const Shape* const shapes[], std::size_t count)
{
  double total_area = 0.0;
  for (std::size_t i = 0; i < count; ++i)
  {
    total_area += shapes[i]->getArea();
  }
  return detail::finiteResult(total_area);
}

chizhova::rectangle_t chizhova::getGroupFrame(const Shape* const shapes[], std::size_t count)
{
  if (count == 0)
  {
    throw std::invalid_argument("The group must contain at least one shape.");
  }

  Bounds group = getBounds(shapes[0]->getFrameRect());
  for (std::size_t i = 1; i < count; ++i)
  {
    const Bounds bounds = getBounds(shapes[i]->getFrameRect());
    group.left = std::min(group.left, bounds.left);
    group.right = std::max(group.right, bounds.right);
    group.bottom = std::min(group.bottom, bounds.bottom);
    group.top = std::max(group.top, bounds.top);
  }

  const double width = detail::finiteResult(group.right - group.left);
  const double height = detail::finiteResult(group.top - group.bottom);
  constexpr double half = 0.5;
  return {width, height, {group.left + width * half, group.bottom + height * half}};
}

void chizhova::scaleShapes(Shape* const shapes[], std::size_t count, const point_t& pivot, double factor)
{
  detail::validatePoint(pivot);
  detail::validatePositive(factor, "The scale factor must be positive and finite.");
  if (factor == 1.0)
  {
    return;
  }

  for (std::size_t i = 0; i < count; ++i)
  {
    Shape& shape = *shapes[i];
    const point_t center = getCenter(shape);
    const double new_x = scaledCoordinate(center.x, pivot.x, factor);
    const double new_y = scaledCoordinate(center.y, pivot.y, factor);
    shape.scale(factor);
    shape.move({new_x, new_y});
  }
}

void chizhova::printSummary(
    std::ostream& out, const char* title, const Shape* const shapes[], const char* const names[], std::size_t count)
{
  const double area = getTotalArea(shapes, count);
  const rectangle_t frame = getGroupFrame(shapes, count);

  out << title << '\n';
  for (std::size_t i = 0; i < count; ++i)
  {
    out << names[i] << ": area = " << shapes[i]->getArea() << ", ";
    printFrame(out, shapes[i]->getFrameRect());
  }
  out << "Total area = " << area << '\n';
  out << "Group ";
  printFrame(out, frame);
}

void chizhova::runScalingDemo(
    std::istream& input, std::ostream& output, Shape* const shapes[], const char* const names[], std::size_t count)
{
  constexpr int output_precision = 6;
  output << std::setprecision(output_precision);
  printSummary(output, "Before scaling", shapes, names, count);

  output << "Enter the scaling center (x y) and factor:\n";
  const point_t pivot = {readNumber(input), readNumber(input)};
  const double factor = readNumber(input);
  scaleShapes(shapes, count, pivot, factor);
  printSummary(output, "After scaling", shapes, names, count);
}
