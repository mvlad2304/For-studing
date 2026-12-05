#pragma once

struct Vec2 {
	double x = 0.0;
	double y = 0.0;
};

struct Cell {
	int x = 0;
	int y = 0;
};

Cell toCell(Vec2 position);