#pragma once

#include "level.h"

enum class WalkDirection { Forward, Backward };

class Camera {
public:
    explicit Camera(Vec2 position) : position_(position) {}

    Vec2 position() const { return position_; }
    double angle() const { return angle_; }

    void walk(const Level& level, WalkDirection direction);
    void turn(double radians);

private:
    Vec2 position_;
    double angle_ = 0.0;
};