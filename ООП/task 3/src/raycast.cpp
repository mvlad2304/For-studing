#include "raycast.h"

#include <cmath>
#include <limits>

struct AxisStep {
	int direction;
	double next;
	double interval;
};

AxisStep makeAxisStep(double origin, int cell, double rayComponent)
{
	constexpr double noHit = std::numeric_limits<double>::infinity();
	if (rayComponent == 0.0) {
		return {0 ,noHit ,noHit };
	}

	const int direction = rayComponent > 0.0 ? 1 : -1;
	const double boundary = cell + (direction > 0 ? 1.0 : 0.0);
	return { direction, (boundary - origin) / rayComponent, std::abs(1.0 / rayComponent) };
} // namespace

GridHit traceGrid(const Level& level, Vec2 origin, Cell cell, Vec2 ray)
{
	AxisStep x = makeAxisStep(origin.x, cell.x, ray.x);
	AxisStep y = makeAxisStep(origin.y, cell.y, ray.y);
	GridHit hit{ 0.0 };

	while (level.contains(cell)) {
		if (level.symbolAt(cell) == '#') {
			hit.wall = true;
			return hit;
		}

		if (x.next < y.next) {
			cell.x += x.direction;
			hit = { x.next, true, cell.x };
			x.next += x.interval;
		}
		else {
			cell.y += y.direction;
			hit = { y.next, false, cell.y };
			y.next += y.interval;
		}
	}

	return hit;
}