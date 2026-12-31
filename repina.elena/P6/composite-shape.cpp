#include "composite-shape.hpp"
#include <cstddef>
#include <stdexcept>
#include "../common/shape.hpp"

namespace repina {
  std::size_t CompositeShape::size() const
  {
    return length_;
  }

  bool CompositeShape::empty() const
  {
    if (length_ == 0) {
      return true;
    }
    return false;
  }

  Shape& CompositeShape::get(std::size_t index)
  {
    return *arr_[index];
  }

  const Shape& CompositeShape::get(std::size_t index) const
  {
    return *arr_[index];
  }

  Shape& CompositeShape::at(std::size_t index)
  {
    if (index >= length_) {
      throw std::out_of_range("Index out of bounds");
    }
    return get(index);
  }

  const Shape& CompositeShape::at(std::size_t index) const
  {
    if (index >= length_) {
      throw std::out_of_range("Index out of bounds");
    }
    return get(index);
  }

  Shape& CompositeShape::first()
  {
    return at(0);
  }

  Shape& CompositeShape::last()
  {
    return at(length_ - 1);
  }

  const Shape& CompositeShape::first() const
  {
    return at(0);
  }

  const Shape& CompositeShape::last() const
  {
    return at(length_ - 1);
  }

  void CompositeShape::append(Shape* shape)
  {
    Shape** const res = new Shape*[length_ + 1];
    for (std::size_t i = 0; i < length_; i++) {
      res[i] = arr_[i];
    }
    res[length_] = shape;
    length_++;
    delete[] arr_;
    arr_ = res;
  }

  void CompositeShape::preappend(Shape* shape)
  {
    Shape** const res = new Shape*[length_ + 1];
    res[0] = shape;
    length_++;
    for (std::size_t i = 1; i < length_; i++) {
      res[i] = arr_[i - 1];
    }
    delete[] arr_;
    arr_ = res;
  }

  void CompositeShape::add(Shape* shape, std::size_t index)
  {
    if (index > length_) {
      throw std::out_of_range("Index out of bounds");
    }
    Shape** const res = new Shape*[length_ + 1];
    length_++;
    for (std::size_t i = 0; i < index; i++) {
      res[i] = arr_[i];
    }
    res[index] = shape;
    for (std::size_t i = index + 1; i < length_; i++) {
      res[i] = arr_[i - 1];
    }
    delete[] arr_;
    arr_ = res;
  }

  void CompositeShape::remove(std::size_t index)
  {
    if (index >= length_) {
      throw std::out_of_range("Index out of bounds");
    }
    if (length_ == 1) {
      delete arr_[index];
      delete[] arr_;
      length_--;
      arr_ = nullptr;
      return;
    }
    Shape** const res = new Shape*[length_ - 1];
    for (std::size_t i = 0; i < index; i++) {
      res[i] = arr_[i];
    }
    for (std::size_t i = index; i < length_ - 1; i++) {
      res[i] = arr_[i + 1];
    }
    length_--;
    delete arr_[index];
    delete[] arr_;
    arr_ = res;
  }

  void CompositeShape::dropFirst()
  {
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    remove(length_ - 1);
  }

  void CompositeShape::clear()
  {
    for (std::size_t i = 0; i < length_; i++) {
      delete arr_[i];
    }
    delete[] arr_;
    arr_ = nullptr;
    length_ = 0;
  }

  CompositeShape::~CompositeShape()
  {
    clear();
  }

  CompositeShape::CompositeShape(const CompositeShape& other)
  {
    std::size_t len = 0;
    if (other.length_ == 0) {
      length_ = 0;
      arr_ = nullptr;
      return;
    }
    length_ = other.length_;
    arr_ = new Shape*[length_];
    try {
      for (std::size_t i = 0; i < length_; i++) {
        arr_[i] = other.arr_[i]->clone();
        len++;
      }
    } catch (...) {
      for (std::size_t i = 0; i < len; i++) {
        delete arr_[i];
      }
      delete[] arr_;
      throw;
    }
  }

  CompositeShape::CompositeShape(CompositeShape&& other) noexcept
  {
    arr_ = other.arr_;
    other.arr_ = nullptr;
    length_ = other.length_;
    other.length_ = 0;
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    if (this == &other) {
      return *this;
    }
    CompositeShape temp(other);
    clear();
    arr_ = temp.arr_;
    length_ = temp.length_;
    temp.arr_ = nullptr;
    temp.length_ = 0;
    return *this;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& other)
  {
    if (this == &other) {
      return *this;
    }
    clear();
    arr_ = other.arr_;
    length_ = other.length_;
    other.arr_ = nullptr;
    other.length_ = 0;
    return *this;
  }
}
