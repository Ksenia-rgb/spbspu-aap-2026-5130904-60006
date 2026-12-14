#include "concave.hpp"
#include <stdexcept>
#include <cstddef>
#include <cmath>
namespace repina {
    constexpr std::size_t lenarr = 4;
    constexpr double sconst = 2.0;
    double cross(point_t a, point_t b, point_t c) {
        point_t u = {0.0, 0.0};
        u.x = (b.x - a.x );
        u.y = (b.y - a.y );
        point_t v = {0.0, 0.0};
        v.x = (c.x - b.x );
        v.y = (c.y - b.y );
        double result = u.x * v.y - u.y * v.x;
        return result;
    }
    void checkup(double turn, std::size_t & positive, std::size_t & negative) {
        if (turn > 0) {
            positive++;
        }
        else if (turn == 0) {
            throw std::invalid_argument("three consecutive points are collinear");

        }
        else {
            negative++;

        }

    }

    Concave::Concave(point_t cord1, point_t cord2, point_t cord3, point_t cord4)
        : arr{cord1, cord2, cord3, cord4}
    {
        double turn1 = cross(arr[0], arr[1], arr[2]);
        double turn2 = cross(arr[1], arr[2], arr[3]);
        double turn3 = cross(arr[2], arr[3], arr[0]);
        double turn4 = cross(arr[3], arr[0], arr[1]);
        std::size_t positive = 0;
        std::size_t negative = 0;
        checkup(turn1, positive, negative);
        checkup(turn2, positive, negative);
        checkup(turn3, positive, negative);
        checkup(turn4, positive, negative);
        if (!((positive == 3 && negative == 1) || (positive == 1 && negative == 3))) {
            throw std::invalid_argument("not concave");
        }
        if ((positive == 3 && turn1 < 0) || (positive == 1 && turn1 > 0)) {
            centerIndex = 1;
        }
        if ((positive == 3 && turn2 < 0) || (positive == 1 && turn2 > 0)) {
            centerIndex = 2;
        }
        if ((positive == 3 && turn3 < 0) || (positive == 1 && turn3 > 0)) {
            centerIndex = 3;
        }
        if ((positive == 3 && turn4 < 0) || (positive == 1 && turn4 > 0)) {
            centerIndex = 0;
        }
    }

    double Concave::getArea() const {
        double sum = 0.0;
        for (std::size_t i = 0; i < lenarr; i++) {
            sum += arr[i].x  * arr[(i + 1) % lenarr].y - arr[i].y * arr[(i + 1) % lenarr].x;
        }
        return std::abs(sum) / sconst;
    }

    rectangle_t Concave::getFrameRect() const {
        double minX = arr[0].x, maxX = arr[0].x, minY = arr[0].y, maxY = arr[0].y;
        for (std::size_t i = 1; i < lenarr; i++) {
            if (arr[i].x < minX) {
                minX = arr[i].x;
            }
            if (arr[i].x > maxX) {
                maxX = arr[i].x;
            }
            if (arr[i].y < minY) {
                minY = arr[i].y;
            }
            if (arr[i].y > maxY) {
                maxY = arr[i].y;
            }
        }
        rectangle_t rect;
        rect.width = maxX - minX;
        rect.height = maxY - minY;
        rect.pos.x = (minX + maxX) / 2.0;
        rect.pos.y = (minY + maxY) / 2.0;
        return rect;
    }

    void Concave::move(double dx, double dy) {
        for (std::size_t i = 0; i < lenarr; i++) {
            arr[i].x += dx;
            arr[i].y += dy;
        }
    }
    void Concave::move(point_t end) {
        double dx = end.x - arr[centerIndex].x;
        double dy = end.y - arr[centerIndex].y;
        move(dx, dy);
    }
    void Concave::scale(double k) {
        if (k <= 0) {
            throw std::invalid_argument("k must be positive");
        }
        point_t cordCentre = arr[centerIndex];
        for (std::size_t i = 0; i < lenarr; i++) {
            arr[i].x = cordCentre.x + (arr[i].x- cordCentre.x) * k;
            arr[i].y = cordCentre.y + (arr[i].y - cordCentre.y) * k;
        }
    }

}
