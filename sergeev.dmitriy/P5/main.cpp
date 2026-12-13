#include <exception>
#include <iostream>

#include "../common/shape-operations.hpp"
#include "../common/demo.hpp"

int main()
{
  try
  {
    sergeev::DemoShapes demo;
    sergeev::Shape *const shapes[] = {&demo.rect1, &demo.rect2, &demo.ellipse, &demo.polygon, &demo.polygon_copy};
    const size_t count = sizeof(shapes) / sizeof(shapes[0]);
    return sergeev::runDemo(shapes, count);
  }
  catch (const std::exception &error)
  {
    std::cerr << error.what() << '\n';
    return 2;
  }
}
