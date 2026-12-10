#pragma once

#include "level.h"

#include <limits>

struct GridHit {
	double distance = std::numeric_limits<double>::infinity();
	bool crossedX = false;
	int cellCoordinate = 0;
	bool wall = false;
};

GridHit traceGrid(const Level& level, Vec2 origin, Cell cell, Vec2 ray);