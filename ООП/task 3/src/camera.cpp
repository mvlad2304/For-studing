#include "camera.h"

#include <cmath>

namespace {

    bool isWalkable(const Level& level, Vec2 position)
    {
        const Cell cell = toCell(position);
        return level.contains(cell) && level.symbolAt(cell) != '#';
    }

} // namespace


void Camera::walk(const Level& level, WalkDirection direction)
{
    constexpr double step = 0.25;
    const double distance = direction == WalkDirection::Forward ? step : -step;

    // Проверяем X и Y по очереди, чтобы камера могла скользить вдоль стены.
    const Vec2 nextX{ position_.x + distance * std::cos(angle_), position_.y };
    if (isWalkable(level, nextX)) {
        position_ = nextX;
    }

    const Vec2 nextY{ position_.x, position_.y + distance * std::sin(angle_) };
    if (isWalkable(level, nextY)) {
        position_ = nextY;
    }
}

void Camera::turn(double radians)
{
    angle_ += radians;
}