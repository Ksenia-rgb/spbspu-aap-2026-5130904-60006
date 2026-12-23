#include "polymorphic-composite-shape.hpp"
#include <algorithm>
#include <type_traits>
#include <vector>
#include "shape-common.hpp"
#include "shape-utilities.hpp"

namespace
{
  template< class ShapeType >
  void collectLeaves(ShapeType& shape, std::vector< ShapeType* >& leaves)
  {
    using Composite = typename std::conditional< std::is_const< ShapeType >::value,
        const chizhova::PolymorphicCompositeShape, chizhova::PolymorphicCompositeShape >::type;
    auto* composite = dynamic_cast< Composite* >(&shape);
    if (composite != nullptr)
    {
      for (std::size_t i = 0; i < composite->size(); ++i)
      {
        collectLeaves(composite->at(i), leaves);
      }
    }
    else if (std::find(leaves.begin(), leaves.end(), &shape) == leaves.end())
    {
      leaves.push_back(&shape);
    }
  }
}

std::unique_ptr< chizhova::Shape > chizhova::PolymorphicCompositeShape::clone() const
{
  return std::make_unique< PolymorphicCompositeShape >(*this);
}

double chizhova::PolymorphicCompositeShape::getArea() const
{
  const auto shapes = getView();
  return getTotalArea(shapes.get(), size());
}

chizhova::rectangle_t chizhova::PolymorphicCompositeShape::getFrameRect() const
{
  std::vector< const Shape* > leaves;
  collectLeaves(static_cast< const Shape& >(*this), leaves);
  return getGroupFrame(leaves.data(), leaves.size());
}

void chizhova::PolymorphicCompositeShape::move(const point_t& position)
{
  detail::validatePoint(position);
  std::vector< Shape* > leaves;
  collectLeaves(static_cast< Shape& >(*this), leaves);
  if (!leaves.empty())
  {
    const point_t center = getGroupFrame(leaves.data(), leaves.size()).pos;
    move(position.x - center.x, position.y - center.y);
  }
}

void chizhova::PolymorphicCompositeShape::move(double dx, double dy)
{
  detail::validatePoint({dx, dy});
  std::vector< Shape* > leaves;
  collectLeaves(static_cast< Shape& >(*this), leaves);
  for (Shape* shape : leaves)
  {
    shape->move(dx, dy);
  }
}

void chizhova::PolymorphicCompositeShape::scale(double factor)
{
  detail::validatePositive(factor, "The scale factor must be positive and finite.");
  std::vector< Shape* > leaves;
  collectLeaves(static_cast< Shape& >(*this), leaves);
  if (!leaves.empty())
  {
    const point_t center = getGroupFrame(leaves.data(), leaves.size()).pos;
    scaleShapes(leaves.data(), leaves.size(), center, factor);
  }
}
