#include "geometry.h"

#include <cmath>
#include <limits>
#include <stdexcept>

Cell toCell(Vec2 position) {
	if (!std::isfinite(position.x) || !std::isfinite(position.y)) {
		throw std::invalid_argument("Position coordinates must be finite.");
	}

	const double cellX = std::floor(position.x);
	const double cellY = std::floor(position.y);

	const double minCell = static_cast<double>(std::numeric_limits<int>::min());
	const double maxCell = static_cast<double>(std::numeric_limits<int>::max());

	if (cellX < minCell || cellX > maxCell ||
		cellY < minCell || cellY > maxCell) {
		throw std::out_of_range("Position is outside the coordinat range.");
	}

	return Cell{ static_cast<int>(cellX), static_cast<int>(cellY) };
}