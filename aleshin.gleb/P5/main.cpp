#include "../common/base-types.hpp"
#include "../common/circle.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape-utils.hpp"
#include "../common/shape.hpp"
#include "../common/square.hpp"
#include <cstddef>
#include <iostream>
#include <stdexcept>

static constexpr int EXIT_CODE_OK = 0;
static constexpr int EXIT_CODE_ERROR = 1;

static constexpr std::size_t SHAPES_COUNT = 5;

static void printFrame(std::ostream &out, const aleshin::rectangle_t &r) {
  out << "[center: (" << r.pos.x << ", " << r.pos.y << "), width: " << r.width
      << ", height: " << r.height << "]";
}

static void printInfo(std::ostream &out, const char *const title,
                      const aleshin::Shape *const *const shapes,
                      const std::size_t n, const char *const *const names) {
  out << "=== " << title << " ===\n";
  for (std::size_t i = 0; i < n; ++i) {
    out << names[i] << ": area = " << shapes[i]->getArea() << ", frame = ";
    printFrame(out, shapes[i]->getFrameRect());
    out << "\n";
  }
  out << "Total area: " << aleshin::getTotalArea(shapes, n) << "\n";
  out << "Total frame: ";
  printFrame(out, aleshin::getTotalFrameRect(shapes, n));
  out << "\n";
}

static void deleteAll(aleshin::Shape *const *const shapes,
                      const std::size_t n) {
  for (std::size_t i = 0; i < n; ++i) {
    delete shapes[i];
  }
}

int main() {
  using namespace aleshin;

  Shape *shapes[SHAPES_COUNT] = {nullptr, nullptr, nullptr, nullptr, nullptr};
  const char *const names[SHAPES_COUNT] = {"Rectangle (center)",
                                           "Rectangle (corners)", "Square",
                                           "Circle", "Circle (2)"};

  try {
    shapes[0] = new Rectangle(point_t{0.0, 0.0}, 4.0, 2.0);
    shapes[1] = new Rectangle(point_t{-3.0, -1.0}, point_t{-1.0, 3.0});
    shapes[2] = new Square(point_t{5.0, 5.0}, 2.0);
    shapes[3] = new Circle(point_t{-4.0, -4.0}, 1.5);
    shapes[4] = new Circle(point_t{2.0, -3.0}, 1.0);
  } catch (const std::exception &e) {
    std::cerr << "Error: " << e.what() << "\n";
    deleteAll(shapes, SHAPES_COUNT);
    return EXIT_CODE_ERROR;
  }

  int result = EXIT_CODE_OK;
  try {
    printInfo(std::cout, "Before scaling", shapes, SHAPES_COUNT, names);

    point_t p{0.0, 0.0};
    double k = 0.0;
    std::cout << "Enter scale point (x y) and coefficient: ";
    if (!(std::cin >> p.x >> p.y >> k)) {
      std::cerr << "Error: invalid input\n";
      result = EXIT_CODE_ERROR;
    } else {
      scaleAll(shapes, SHAPES_COUNT, p, k);
      printInfo(std::cout, "After scaling", shapes, SHAPES_COUNT, names);
    }
  } catch (const std::exception &e) {
    std::cerr << "Error: " << e.what() << "\n";
    result = EXIT_CODE_ERROR;
  }

  deleteAll(shapes, SHAPES_COUNT);
  return result;
}
