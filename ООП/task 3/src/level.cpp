#include "level.h"

#include <istream>
#include <stdexcept>
#include <string_view>
#include <utility>

Level Level::read(std::istream& input)
{
	return parse(input, true);
}

Level Level::readScene(std::istream& input)
{
	return parse(input, false);
}

Level Level::parse(std::istream& input, bool requireGameplayObjects)
{
	constexpr std::string_view allowedSymbols = "#.PMRabABX+";
	std::vector<std::string> rows;
	std::size_t players = 0;
	std::size_t exits = 0;
	std::size_t enemies = 0;

	std::string line;
	while (std::getline(input, line)) {
		if (!line.empty() && line.back() == '\r') {
			line.pop_back();
		}

		if (line.empty() || (!rows.empty() && line.size() != rows.front().size())) {
			throw std::runtime_error("Map rows must be nonempty and hame equal width");
		}

		for (std::size_t x = 0; x < line.size(); ++x) {
			const char symbol = line[x];
			if (allowedSymbols.find(symbol) == std::string_view::npos) {
				throw std::runtime_error(
					"Unknown map symbol at row " + std::to_string(rows.size() + 1) +
					", column " + std::to_string(x + 1) + "."
				);
			}

			if (symbol == 'P') {
				++players;
			}
			else if (symbol == 'X') {
				++exits;
			}
			else if (symbol == 'M' || symbol == 'R') {
				++enemies;
			}
		}

		rows.push_back(line);
	}

	if (input.bad() || !input.eof()) {
		throw std::runtime_error("Could not read the entire map.");
	}
	if (rows.empty()) {
		throw std::runtime_error("Map is empty.");
	}
	if (requireGameplayObjects && (players != 1 || exits != 1)) {
		throw std::runtime_error("Map must contain exactly one P and one X.");
	}
	if (requireGameplayObjects && enemies == 0) {
		throw std::runtime_error("Map must contain at least one enemy.");
	}
	
	return Level(std::move(rows));
}

Level::Level(std::vector<std::string> rows)
	: rows_(std::move(rows))
{
}

std::size_t Level::width() const
{
	return rows_.empty() ? 0 : rows_.front().size();
}

std::size_t Level::height() const
{
	return rows_.size();
}


bool Level::contains(Cell cell) const
{
	return cell.x >= 0 && cell.y >= 0 &&
		static_cast<std::size_t>(cell.x) < width() &&
		static_cast<std::size_t>(cell.y) < height();
}

char Level::symbolAt(Cell cell) const
{
	if (!contains(cell)) {
		throw std::out_of_range("Cell is outside the map.");
	}

	return rows_[static_cast<std::size_t>(cell.y)][static_cast<std::size_t>(cell.x)];
}