#include <cstddef>
#include <iostream>

#include "../common/rectangle.hpp"
#include "../common/square.hpp"
#include "../common/diamond.hpp"

namespace haidov {
  const int CORRECT_RESULT = 0;
  const int INPUT_ERROR = 1;
  const int MEMORY_ERROR = 2;
  const Rectangle rect1(10.0, 30.0, {5.0, -0.3});
  const Rectangle rect2(5.0, 12.25, {1.2, -2.14});
  const Square sq1(5.0, {1.0, 2.0});
  const Square sq2(7.8, {5.98, -60.3});
  const Diamond diam1(3.5, 4.6, {8.0, -5.3});
  const Diamond diam2(0.87, 9.35, {1.52, -4.2});

  void print(const Shape* const* shapes, size_t shapes_len)
  {
    for (size_t i = 0; i < shapes_len; i++) {
      const auto shape = shapes[i];
      std::cout << (*shape) << "\n";
    }
  }

  int lab()
  {
    const size_t shapes_len = 6;
    const Shape* const shapes[shapes_len] = {&rect1, &rect2, &sq1, &sq2, &diam1, &diam2};
    print(shapes, shapes_len);
    float x = 0;
    float y = 0;
    float scale = 0;
    if (!(std::cin >> x >> y >> scale)) {
      std::cerr << "Input error";
      return INPUT_ERROR;
    }
    if (scale < 0) {
      std::cerr << "Wrong scale";
      return INPUT_ERROR;
    }
    point_t shift{x, y};
    for (size_t i = 0; i < shapes_len; i++) {
      if (i % 2 == 0) {
        shapes[i]->move(x, y);
      } else {
        shapes[i]->move(shift);
      }
      shapes[i]->scale(scale);
    }
    print(shapes, shapes_len);
    return CORRECT_RESULT;
  }
}

int main()
{
  return haidov::lab();
}

