#ifndef CONCAVE_HPP
#define CONCAVE_HPP
#include "shape.hpp"
#include <cstddef>

namespace repina {
    class Concave : public Shape {
    private:
        point_t arr[4];
        std::size_t centerIndex;
    public:
        Concave(point_t cord1, point_t cord2, point_t cord3, point_t cord4);
        double getArea() const override;
        rectangle_t getFrameRect() const override;
        void move(point_t end) override;
        void move(double dx, double dy) override;
        void scale(double k) override;
    };
}
#endif
