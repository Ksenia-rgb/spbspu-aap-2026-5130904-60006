#include <cstddef>
#include <iostream>
#include <stdexcept>
#include "../common/base-types.hpp"
#include "../common/shape.hpp"
#include "../common/shape-utils.hpp"
#include "../common/rectangle.hpp"
#include "../common/square.hpp"
#include "../common/circle.hpp"
#include "../common/composite.hpp"

namespace
{
  const int EXIT_CODE_OK = 0;
  const int EXIT_CODE_ERROR = 1;

  void printFrame(std::ostream & out, const aleshin::rectangle_t & frame)
  {
    out << "[center: (" << frame.pos.x << ", " << frame.pos.y << ")";
    out << ", width: " << frame.width << ", height: " << frame.height << "]";
  }

  double getCompositeArea(const aleshin::Composite & shapes)
  {
    double total = 0.0;

    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      total += shapes.get(i).getArea();
    }

    return total;
  }

  aleshin::rectangle_t getCompositeFrameRect(const aleshin::Composite & shapes)
  {
    if (shapes.empty())
    {
      return aleshin::rectangle_t{0.0, 0.0, aleshin::point_t{0.0, 0.0}};
    }

    const aleshin::rectangle_t first = shapes.first().getFrameRect();

    double min_x = first.pos.x - first.width / 2.0;
    double max_x = first.pos.x + first.width / 2.0;
    double min_y = first.pos.y - first.height / 2.0;
    double max_y = first.pos.y + first.height / 2.0;

    for (std::size_t i = 1; i < shapes.size(); ++i)
    {
      const aleshin::rectangle_t frame = shapes.get(i).getFrameRect();

      const double left = frame.pos.x - frame.width / 2.0;
      const double right = frame.pos.x + frame.width / 2.0;
      const double bottom = frame.pos.y - frame.height / 2.0;
      const double top = frame.pos.y + frame.height / 2.0;

      min_x = left < min_x ? left : min_x;
      max_x = right > max_x ? right : max_x;
      min_y = bottom < min_y ? bottom : min_y;
      max_y = top > max_y ? top : max_y;
    }

    return aleshin::rectangle_t{max_x - min_x, max_y - min_y,
        aleshin::point_t{(min_x + max_x) / 2.0, (min_y + max_y) / 2.0}};
  }

  void printInfo(std::ostream & out, const char * const title,
      const aleshin::Composite & shapes)
  {
    out << "=== " << title << " ===\n";

    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      const aleshin::Shape & shape = shapes.get(i);

      out << "Shape " << i + 1 << ": area = " << shape.getArea() << ", frame = ";
      printFrame(out, shape.getFrameRect());
      out << "\n";
    }

    out << "Total area: " << getCompositeArea(shapes) << "\n";
    out << "Total frame: ";
    printFrame(out, getCompositeFrameRect(shapes));
    out << "\n";
  }

  void scaleAll(aleshin::Composite & shapes, const aleshin::point_t p, const double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("scale coefficient must be positive");
    }

    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      aleshin::scaleAbout(shapes.get(i), p, k);
    }
  }
}

int main()
{
  using namespace aleshin;

  try
  {
    const double RECTANGLE_WIDTH = 4.0;
    const double RECTANGLE_HEIGHT = 2.0;
    const double CORNERS_LEFT = -3.0;
    const double CORNERS_BOTTOM = -1.0;
    const double CORNERS_RIGHT = -1.0;
    const double CORNERS_TOP = 3.0;
    const double SQUARE_CENTER = 5.0;
    const double SQUARE_SIDE = 2.0;
    const double CIRCLE_CENTER = -4.0;
    const double CIRCLE_RADIUS = 1.5;
    const double SMALL_CIRCLE_X = 2.0;
    const double SMALL_CIRCLE_Y = -3.0;
    const double SMALL_CIRCLE_RADIUS = 1.0;

    const Rectangle rectangle(point_t{0.0, 0.0}, RECTANGLE_WIDTH, RECTANGLE_HEIGHT);

    const Rectangle rectangle_by_corners(
        point_t{CORNERS_LEFT, CORNERS_BOTTOM},
        point_t{CORNERS_RIGHT, CORNERS_TOP});

    const Square square(point_t{SQUARE_CENTER, SQUARE_CENTER}, SQUARE_SIDE);

    const Circle circle(point_t{CIRCLE_CENTER, CIRCLE_CENTER}, CIRCLE_RADIUS);

    const Circle small_circle(
        point_t{SMALL_CIRCLE_X, SMALL_CIRCLE_Y}, SMALL_CIRCLE_RADIUS);

    Composite shapes;

    shapes.append(rectangle);
    shapes.append(rectangle_by_corners);
    shapes.append(square);
    shapes.append(circle);
    shapes.append(small_circle);

    printInfo(std::cout, "Before scaling", shapes);

    point_t p{0.0, 0.0};
    double k = 0.0;

    std::cout << "Enter scale point (x y) and coefficient: ";

    if (!(std::cin >> p.x >> p.y >> k))
    {
      std::cerr << "Error: invalid input\n";
      return EXIT_CODE_ERROR;
    }

    scaleAll(shapes, p, k);

    printInfo(std::cout, "After scaling", shapes);
  }
  catch (const std::exception & error)
  {
    std::cerr << "Error: " << error.what() << "\n";
    return EXIT_CODE_ERROR;
  }

  return EXIT_CODE_OK;
}
