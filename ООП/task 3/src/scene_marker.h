#pragma once

#include "geometry.h"

enum class MarkerShape {
    Column,
    Round
};

struct SceneMarker {
    Vec2 position;
    char symbol = '@';
    MarkerShape shape = MarkerShape::Column;
};