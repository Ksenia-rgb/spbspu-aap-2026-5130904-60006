#include "rectangle.hpp"
#include <stdexcept>
namespace repina {
    Rectangle::Rectangle(double width, double height, point_t pos)
        : rect{width, height, pos}
    {
        if (rect.width <= 0 || rect.height <= 0) {
            throw std::invalid_argument("width and height must be positive");
        }
    }

    double Rectangle::getArea() const {
        return rect.width * rect.height;
    }

    rectangle_t Rectangle::getFrameRect() const {
        return rect;
    }
    void Rectangle::move(point_t end) {
        rect.pos.x = end.x;
        rect.pos.y = end.y;
    }
    void Rectangle::move(double dx, double dy) {
        rect.pos.x += dx;
        rect.pos.y += dy;
    }
    void Rectangle::scale(double k) {
        if (k <= 0) {
            throw std::invalid_argument("k must be positive");
        }
        rect.width *= k;
        rect.height *= k;
    }
}
