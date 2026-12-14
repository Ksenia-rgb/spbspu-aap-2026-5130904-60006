#include "xquare.hpp"
#include <stdexcept>
#include <cmath>

namespace repina {
    Xquare::Xquare(double lenth, point_t pos)
        : lenth{lenth},
      pos{pos}
    {
        if (lenth <= 0) {
            throw std::invalid_argument("length must positive");
        }
    }
    double Xquare::getArea() const {
        return lenth * lenth;
    }
    rectangle_t Xquare::getFrameRect() const {
        double dig = std::sqrt((lenth * lenth) * 2);
        rectangle_t rect{dig, dig, pos};
        return rect;
    }
    void Xquare::move(point_t end) {
        pos.x = end.x;
        pos.y = end.y;
    }
    void Xquare::move(double dx, double dy) {
        pos.x += dx;
        pos.y += dy;
    }

    void Xquare::scale(double k) {
        if (k <= 0) {
            throw std::invalid_argument("k must positive");
        }
        lenth *= k;
    }
}
