#include "rectangle.hpp"
#include <stdexcept>

aleshin::Rectangle::Rectangle(const point_t center, const double width,
                              const double height)
    : rect_{width, height, center} {
  if (width <= 0.0 || height <= 0.0) {
    throw std::invalid_argument("rectangle sides must be positive");
  }
}

aleshin::Rectangle::Rectangle(const point_t leftBottom, const point_t rightTop)
    : rect_{rightTop.x - leftBottom.x, rightTop.y - leftBottom.y,
            point_t{(leftBottom.x + rightTop.x) / 2,
                    (leftBottom.y + rightTop.y) / 2}} {
  if (rect_.width <= 0.0 || rect_.height <= 0.0) {
    throw std::invalid_argument("invalid rectangle corners");
  }
}

double aleshin::Rectangle::getArea() const {
  return rect_.width * rect_.height;
}

aleshin::rectangle_t aleshin::Rectangle::getFrameRect() const { return rect_; }

void aleshin::Rectangle::move(const point_t p) { rect_.pos = p; }

void aleshin::Rectangle::move(const double dx, const double dy) {
  rect_.pos.x += dx;
  rect_.pos.y += dy;
}

void aleshin::Rectangle::scale(const double k) {
  if (k <= 0.0) {
    throw std::invalid_argument("scale coefficient must be positive");
  }
  rect_.width *= k;
  rect_.height *= k;
}
