#include <iostream>
#include <cstddef>
#include <stdexcept>
#include "../common/concave.hpp"
#include "../common/rectangle.hpp"
#include "../common/xquare.hpp"

namespace repina {
    constexpr std::size_t lenShapes = 3;
    constexpr std::size_t inputError = 1;
    bool checkInput() {
        if (std::cin.bad()){
            std::cerr << "Input error\n";
            return false;
        }

        if (std::cin.fail()) {
            std::cerr << "Input error\n";
            return false;
        }
        return true;
    }
    rectangle_t allFrame(Shape* shapes[]) {
        repina::rectangle_t firstFrame = shapes[0]->getFrameRect();
        double minX = firstFrame.pos.x - firstFrame.width / 2.0;
        double maxX = firstFrame.pos.x + firstFrame.width / 2.0;
        double minY = firstFrame.pos.y - firstFrame.height / 2.0;
        double maxY = firstFrame.pos.y + firstFrame.height / 2.0;

        for (std::size_t i = 0; i < repina::lenShapes; i++) {
            repina::rectangle_t frame = shapes[i]->getFrameRect();
            double leftX = frame.pos.x - frame.width / 2.0;
            double rightX = frame.pos.x + frame.width / 2.0;
            if (leftX < minX) {
                minX = leftX;
            }
            if (rightX > maxX) {
                maxX = rightX;
            }
            double leftY = frame.pos.y - frame.height / 2.0;
            double rightY = frame.pos.y + frame.height / 2.0;
            if (leftY < minY) {
                minY = leftY;
            }
            if (rightY > maxY) {
                maxY = rightY;
            }

        }
        rectangle_t rect;
        rect.width = maxX - minX;
        rect.height = maxY - minY;
        rect.pos.x = (minX + maxX) / 2.0;
        rect.pos.y = (minY + maxY) / 2.0;
        return rect;
    }
    void scaleShapes(Shape* shapes[], point_t newpoint, double k) {
        if (k <= 0) {
            throw std::invalid_argument("k must be greater than 0.");
        }
        for (std::size_t i = 0; i < repina::lenShapes; i++) {
            rectangle_t before = shapes[i]->getFrameRect();
            shapes[i]->move(newpoint);
            rectangle_t after = shapes[i]->getFrameRect();
            double dx = before.pos.x - after.pos.x;
            double dy = before.pos.y - after.pos.y;
            shapes[i]->scale(k);
            shapes[i]->move(dx*k, dy*k);
        }
    }
    void printShapes(Shape* shapes[]) {
        double sum = 0.0;

        for (std::size_t i = 0; i < repina::lenShapes; i++) {
            sum += shapes[i]->getArea();
            std::cout << shapes[i]->getArea() << "\n";
            repina::rectangle_t frame = shapes[i]->getFrameRect();
            std::cout << frame.width << " " << frame.height << " " << frame.pos.x << " " << frame.pos.y << "\n";

        }
        std::cout << sum << "\n";
        repina::rectangle_t totalFrame = repina::allFrame(shapes);
        std::cout << totalFrame.width << " " << totalFrame.height << " " << totalFrame.pos.x << " " << totalFrame.pos.y << "\n";
    }
}
int main() {
    repina::point_t arr[4] = {
        {0.0, 0.0},
        {4.0, 0.0},
        {1.0, 1.0},
        {0.0, 4.0}
    };
    repina::Rectangle rect(3.0, 5.0, {3.0, 4.0});
    repina::Xquare square{3.0, {4.0, 5.0}};
    repina::Concave concave(arr[0], arr[1], arr[2], arr[3]);
    repina::Shape* shapes[repina::lenShapes]{&rect, &square, &concave};
    repina::printShapes(shapes);
    repina::point_t newp = {0.0, 0.0};
    std::cin >> newp.x >> newp.y;
    if (!repina::checkInput()) {
        return repina::inputError;
    }
    double k = 0.0;
    std::cin >> k;
    if (!repina::checkInput()) {
        return repina::inputError;
    }
    try {
        repina::scaleShapes(shapes, newp, k);
    }
    catch (const std::invalid_argument& e) {
        std::cerr << e.what() << std::endl;
        return repina::inputError;
    }
    repina::printShapes(shapes);
}
