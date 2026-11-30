#include <iostream>
#include <stdexcept>
#include "../common/rectangle.hpp"
#include "../common/square.hpp"
#include "../common/rubber.hpp"

namespace braterskaia
{
  void printReport(const Shape* const* shapes, std::size_t count)
  {
    double total_area = 0.0;
    for (std::size_t i = 0; i < count; ++i)
    {
      const rectangle_t frame = shapes[i]->getFrameRect();
      std::cout << "Shape " << i + 1 << " Area: " << shapes[i]->getArea() << '\n';
      std::cout << "  Frame: pos(" << frame.pos.x << ", " << frame.pos.y << ") w=" << frame.width << " h=" << frame.height << '\n';
      total_area += shapes[i]->getArea();
    }
    std::cout << "Total Area: " << total_area << '\n';
  }

  void scaleShapeAroundPoint(Shape* shape, const point_t & point, double k)
  {
    const rectangle_t frame = shape->getFrameRect();
    const double dx = frame.pos.x - point.x;
    const double dy = frame.pos.y - point.y;
    
    shape->move(-frame.pos.x, -frame.pos.y); 
    shape->scale(k); 
    shape->move(point.x + dx * k, point.y + dy * k); 
  }
}

int main()
{
  using namespace braterskaia;

  try
  {
    Shape* shapes[3];
    shapes[0] = new Rectangle(10.0, 5.0);
    shapes[1] = new Square({5.0, 5.0}, 4.0);
    shapes[2] = new Rubber({0.0, 0.0}, 10.0, 2.0, {3.0, 0.0});
    
    std::cout << "--- Before scaling ---\n";
    printReport(shapes, 3);

    std::cout << "Enter scale point (x y) and coefficient k: ";
    point_t anchor;
    double k;
    if (!(std::cin >> anchor.x >> anchor.y >> k))
    {
      std::cerr << "Error: invalid input\n";
      for (int i = 0; i < 3; ++i) { delete shapes[i]; }
      return 1;
    }

    if (k <= 0.0)
    {
      std::cerr << "Error: scale coefficient must be positive\n";
      for (int i = 0; i < 3; ++i) { delete shapes[i]; }
      return 1;
    }

    for (int i = 0; i < 3; ++i)
    {
      scaleShapeAroundPoint(shapes[i], anchor, k);
    }

    std::cout << "\n--- After scaling ---\n";
    printReport(shapes, 3);

    for (int i = 0; i < 3; ++i) { delete shapes[i]; }
  }
  catch (const std::exception & e)
  {
    std::cerr << "Exception: " << e.what() << '\n';
    return 1;
  }

  return 0;
}
