#pragma once

#include "geometry.h"

#include <cstddef>
#include <iosfwd>
#include <string>
#include <vector>

class Level {
public:
	static Level read(std::istream& input);

	std::size_t width() const;
	std::size_t height() const;
	bool contains(Cell cell) const;
	char symbolAt(Cell cell) const;

private:
	explicit Level(std::vector<std::string> rows);

	std::vector<std::string> rows_;
};