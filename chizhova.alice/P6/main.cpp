#include <exception>
#include <iostream>
#include <stdexcept>
#include "../common/composite-shape.hpp"
#include "../common/polymorphic-composite-shape.hpp"
#include "../common/shape-utilities.hpp"
#include "../common/demo-shapes.hpp"

int main()
{
  try
  {
    const chizhova::DemoShapes samples;

    chizhova::CompositeShape polygons;
    polygons.append(samples.regular);

    chizhova::CompositeShape figures;
    figures.append(polygons);
    figures.preappend(samples.rectangle);
    figures.merge(polygons);
    figures.append(samples.ring);

    chizhova::PolymorphicCompositeShape inner;
    inner.append(samples.ring);
    inner.append(samples.rectangle);

    chizhova::PolymorphicCompositeShape outer;
    outer.append(samples.regular);
    outer.append(static_cast< const chizhova::Shape& >(inner));
    figures.append(static_cast< const chizhova::Shape& >(outer));

    const auto shapes = figures.getView();
    const char* const names[] = {"Rectangle", "Regular", "Ring", "CompositeShape"};
    chizhova::runScalingDemo(std::cin, std::cout, shapes.get(), names, figures.size());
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
