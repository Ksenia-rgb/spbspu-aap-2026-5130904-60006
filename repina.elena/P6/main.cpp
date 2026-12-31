#include <iostream>
#include <memory>
#include <stdexcept>
#include "../common/concave.hpp"
#include "../common/rectangle.hpp"
#include "../common/xquare.hpp"
#include "../common/demo.hpp"
#include "composite-shape.hpp"

namespace repina {
  void appendOwned(CompositeShape& shapes, Shape* shape)
  {
    std::unique_ptr< Shape > ptr(shape);
    shapes.append(ptr.get());
    ptr.release();
  }
}

int main()
{
  try {
    constexpr double concave_extent = 4.0;
    constexpr double rect_width = 3.0;
    constexpr double rect_height = 5.0;
    constexpr double square_side = 3.0;
    constexpr repina::point_t rect_pos{3.0, 4.0};
    constexpr repina::point_t square_pos{4.0, 5.0};

    const repina::point_t arr[4] = {{0.0, 0.0}, {concave_extent, 0.0}, {1.0, 1.0}, {0.0, concave_extent}};

    repina::CompositeShape shapes;

    repina::Rectangle* const rect = new repina::Rectangle(rect_width, rect_height, rect_pos);
    repina::appendOwned(shapes, rect);

    repina::Xquare* const square = new repina::Xquare(square_side, square_pos);
    repina::appendOwned(shapes, square);

    repina::Concave* const concave = new repina::Concave(arr[0], arr[1], arr[2], arr[3]);
    repina::appendOwned(shapes, concave);

    const auto get_shape = [&shapes](std::size_t i) -> repina::Shape&
    {
      return shapes.get(i);
    };

    repina::demo::printShapes(shapes.size(), get_shape);

    repina::point_t newp{0.0, 0.0};
    double k = 0.0;

    std::cin >> newp.x >> newp.y >> k;

    if (!repina::demo::checkInput()) {
      return 1;
    }

    repina::demo::scaleShapes(shapes.size(), get_shape, newp, k);

    repina::demo::printShapes(shapes.size(), get_shape);
  } catch (const std::exception& e) {
    std::cerr << e.what() << "\n";
    return 1;
  }

  return 0;
}
