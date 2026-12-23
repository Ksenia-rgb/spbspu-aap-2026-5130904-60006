#include <cstddef>
#include <exception>
#include <iostream>
#include <stdexcept>
#include "../common/shape-utilities.hpp"
#include "../common/demo-shapes.hpp"

int main()
{
  try
  {
    chizhova::DemoShapes samples;

    chizhova::Shape* const shapes[] = {&samples.rectangle, &samples.regular, &samples.ring};
    const char* const names[] = {"Rectangle", "Regular", "Ring"};
    const std::size_t count = sizeof(shapes) / sizeof(shapes[0]);

    chizhova::runScalingDemo(std::cin, std::cout, shapes, names, count);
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
