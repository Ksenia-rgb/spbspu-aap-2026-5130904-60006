#ifndef DEMO_HPP
#define DEMO_HPP

#include "shape.hpp"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <stdexcept>

namespace repina {
  namespace demo {
    inline bool checkInput()
    {
      if (!std::cin) {
        std::cerr << "Input error\n";
        return false;
      }
      return true;
    }

    template< class Getter >
    rectangle_t allFrame(std::size_t length, Getter get)
    {
      if (length == 0) {
        throw std::invalid_argument("Empty collection");
      }

      constexpr double divisor = 2.0;

      const rectangle_t first_frame = get(0).getFrameRect();

      double min_x = first_frame.pos.x - first_frame.width / divisor;
      double max_x = first_frame.pos.x + first_frame.width / divisor;
      double min_y = first_frame.pos.y - first_frame.height / divisor;
      double max_y = first_frame.pos.y + first_frame.height / divisor;

      for (std::size_t i = 1; i < length; i++) {
        const rectangle_t frame = get(i).getFrameRect();

        min_x = std::min(min_x, frame.pos.x - frame.width / divisor);
        max_x = std::max(max_x, frame.pos.x + frame.width / divisor);
        min_y = std::min(min_y, frame.pos.y - frame.height / divisor);
        max_y = std::max(max_y, frame.pos.y + frame.height / divisor);
      }

      rectangle_t rect;
      rect.width = max_x - min_x;
      rect.height = max_y - min_y;
      rect.pos.x = (min_x + max_x) / divisor;
      rect.pos.y = (min_y + max_y) / divisor;

      return rect;
    }

    template< class Getter >
    void scaleShapes(std::size_t length, Getter get, point_t newpoint, double k)
    {
      if (!std::isfinite(k) || k <= 0 || !std::isfinite(newpoint.x) || !std::isfinite(newpoint.y)) {
        throw std::invalid_argument("Invalid scaling parameters");
      }

      for (std::size_t i = 0; i < length; i++) {
        Shape &shape = get(i);

        const rectangle_t before = shape.getFrameRect();

        shape.move(newpoint);

        const rectangle_t after = shape.getFrameRect();

        const double dx = before.pos.x - after.pos.x;
        const double dy = before.pos.y - after.pos.y;

        shape.scale(k);
        shape.move(dx * k, dy * k);
      }
    }

    template< class Getter >
    void printShapes(std::size_t length, Getter get)
    {
      double sum = 0.0;

      for (std::size_t i = 0; i < length; i++) {
        const Shape &shape = get(i);

        const double area = shape.getArea();
        sum += area;

        std::cout << area << "\n";

        const rectangle_t frame = shape.getFrameRect();

        std::cout << frame.width << " " << frame.height << " " << frame.pos.x << " " << frame.pos.y << "\n";
      }

      std::cout << sum << "\n";

      const rectangle_t total_frame = allFrame(length, get);

      std::cout << total_frame.width << " " << total_frame.height << " " << total_frame.pos.x << " "
                << total_frame.pos.y << "\n";
    }
  }
}

#endif
