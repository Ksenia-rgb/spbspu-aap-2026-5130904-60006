#include <exception>
#include <iostream>
#include <demo.hpp>
#include "composite-shape.hpp"

int main()
{
  try {
    zorin::DemoFigures figures;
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
