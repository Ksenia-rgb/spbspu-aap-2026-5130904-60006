#ifndef ZAKIROV_POLYGON_HPP
#define ZAKIROV_POLYGON_HPP

#include <cstddef>
#include "../shape.hpp"

namespace zakirov {
  class Polygon final: public Shape {
  public:
    // Вершины идут по контуру, по часовой стрелке или против неё.
    Polygon(const point_t* points, std::size_t size);
    Polygon(const Polygon&) = delete;
    Polygon& operator=(const Polygon&) = delete;
    ~Polygon() override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t pos) override;
    void move(double dx, double dy) override;
    void scale(double coefficient) override;

  private:
    point_t* points_;
    std::size_t size_;
    point_t getCenter() const;
  };
}

#endif
