#include <exception>
#include <iostream>
#if __has_include(<demo.hpp>)
#include <demo.hpp>
#else
#include "../common/demo.hpp"
#endif

int main()
{
  try {
    zorin::DemoFigures figures;
    zorin::Shape * shapes[] = {&figures.rect, &figures.rubber, &figures.concave};
    return zorin::runDemo(shapes, sizeof(shapes) / sizeof(shapes[0]));
  } catch (const std::exception & e) {
    std::cerr << e.what() << '\n';
    return 1;
  }
}
