#include <exception>
#include <iostream>
#if __has_include(<demo.hpp>)
#include <demo.hpp>
#else
#include "../common/demo.hpp"
#endif
#include "composite-shape.hpp"

int main()
{
  try {
    const zorin::DemoFigures figures;
    zorin::CompositeShape shapes;
    shapes.append(figures.rubber);
    shapes.preappend(figures.rect);
    shapes.add(shapes.size(), figures.concave);
    return zorin::runDemo(shapes.data(), shapes.size());
  } catch (const std::exception & e) {
    std::cerr << e.what() << '\n';
    return 1;
  }
}
