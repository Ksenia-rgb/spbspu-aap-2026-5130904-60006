#include <cstddef>
#include <exception>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include "../common/shape-utilities.hpp"
#include "../common/shapes/rectangle.hpp"
#include "../common/shapes/regular.hpp"
#include "../common/shapes/ring.hpp"

namespace chizhova
{
  double readNumber(std::istream& input);
}

double chizhova::readNumber(std::istream& input)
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

int main()
{
  try
  {
    constexpr chizhova::rectangle_t sample_rectangle = {4.0, 3.0, {2.0, 1.0}};
    constexpr chizhova::point_t polygon_center = {-2.0, 3.0};
    constexpr double polygon_vertices = 5.0;
    constexpr chizhova::point_t ring_center = {3.0, -2.0};
    constexpr double outer_radius = 3.0;
    constexpr double inner_radius = 1.0;
    constexpr int output_precision = 6;

    chizhova::Rectangle rectangle(sample_rectangle.pos, sample_rectangle.width, sample_rectangle.height);
    chizhova::Regular regular(polygon_center, polygon_vertices);
    chizhova::Ring ring(ring_center, outer_radius, inner_radius);

    chizhova::Shape* const shapes[] = {&rectangle, &regular, &ring};
    const char* const names[] = {"Rectangle", "Regular", "Ring"};
    const std::size_t count = sizeof(shapes) / sizeof(shapes[0]);

    std::cout << std::setprecision(output_precision);
    chizhova::printSummary(std::cout, "Before scaling", shapes, names, count);

    std::cout << "Enter the scaling center (x y) and factor:\n";
    const chizhova::point_t pivot = {chizhova::readNumber(std::cin), chizhova::readNumber(std::cin)};
    const double factor = chizhova::readNumber(std::cin);

    chizhova::scaleShapes(shapes, count, pivot, factor);
    chizhova::printSummary(std::cout, "After scaling", shapes, names, count);
  }
  catch (const std::invalid_argument& error)
  {
    std::cerr << error.what() << '\n';
    return 1;
  }
  catch (const std::exception& error)
  {
    std::cerr << error.what() << '\n';
    return 2;
  }
  return 0;
}
