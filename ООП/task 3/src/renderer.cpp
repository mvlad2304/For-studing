#include "renderer.h"
#include "raycast.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <cstddef>

namespace {

    constexpr double cameraPlaneHalfWidth = 0.66;

    constexpr double noHit = std::numeric_limits<double>::infinity();

    bool sameFace(const GridHit& hit, const GridHit& neighbor)
    {
        return std::isfinite(neighbor.distance)
            && hit.crossedX == neighbor.crossedX
            && hit.cellCoordinate == neighbor.cellCoordinate;
    }

} // namespace

std::vector<std::string> renderScene(
    const Level& level, Vec2 camera, double angle, int width, int height,
    const std::vector<SceneMarker>& markers)
{
    if (width <= 0 || height <= 0 || !std::isfinite(angle)) {
        throw std::invalid_argument("Invalid frame size or camera angle.");
    }

    const Cell start = toCell(camera);
    if (!level.contains(start) || level.symbolAt(start) == '#') {
        throw std::invalid_argument("Camera must be inside the map and outside walls.");
    }

    // Сначала рисуем потолок и пол.
    std::vector<std::string> frame(height, std::string(width, ' '));
    for (int row = height / 2; row < height; ++row) {
        frame[row].assign(width, '.');
    }

    const Vec2 forward{ std::cos(angle), std::sin(angle) };
    const Vec2 right{ -forward.y, forward.x };

    // Сначала собираем попадания: для контура понадобятся соседние лучи.
    std::vector<GridHit> hits(width);
    std::vector<double> columnDepth(width, noHit);

    for (int column = 0; column < width; ++column) {
        const double offset = cameraPlaneHalfWidth * (2.0 * (column + 0.5) / width - 1.0);
        const Vec2 ray{ forward.x + offset * right.x, forward.y + offset * right.y };
        const GridHit hit = traceGrid(level, camera, start, ray);
        if (hit.wall) {
            hits[column] = hit;
            columnDepth[column] = hit.distance;
        }
    }

    for (int column = 0; column < width; ++column) {
        const GridHit& hit = hits[column];
        if (!std::isfinite(hit.distance)) {
            continue;
        }

        // Рисуем стык со стороны ближней стены. При равной глубине — справа.
        const bool leftEdge = column > 0
            && !sameFace(hit, hits[column - 1])
            && hit.distance <= hits[column - 1].distance;
        const bool rightEdge = column + 1 < width
            && !sameFace(hit, hits[column + 1])
            && hit.distance < hits[column + 1].distance;
        const bool verticalEdge = leftEdge || rightEdge;

        const double projectedHeight = height / std::max(hit.distance, 0.01);
        const int wallHeight = static_cast<int>(
            std::clamp(projectedHeight, 1.0, static_cast<double>(height)));
        const int top = (height - wallHeight) / 2;
        const int bottom = top + wallHeight - 1;

        for (int row = top; row <= bottom; ++row) {
            frame[row][column] = verticalEdge ? '|' : '#';
        }

        // Верх и низ видны, пока проекция стены помещается в кадр.
        if (projectedHeight <= height) {
            const char border = verticalEdge ? '+' : '-';
            frame[top][column] = border;
            frame[bottom][column] = border;
        }
    }

    std::vector<std::vector<double>> markerDepth(height, std::vector<double>(width, noHit));

    for (const SceneMarker& marker : markers) {
        const Vec2 relative{ marker.position.x - camera.x, marker.position.y - camera.y };
        const double depth = relative.x * forward.x + relative.y * forward.y;
        if (!std::isfinite(depth) || depth <= 0.0) {
            continue;
        }

        const double side = relative.x * right.x + relative.y * right.y;
        const double screenX = (side / depth / cameraPlaneHalfWidth + 1.0) * 0.5;
        if (!(screenX >= 0.0 && screenX < 1.0)) {
            continue;
        }

        const bool round = marker.shape == MarkerShape::Round;
        const double projectedSize = (round ? 0.20 : 0.50) * height / depth;
        const double rows = round ? std::round(projectedSize) : projectedSize;
        const int maxRows = round ? std::min(3, height) : height;
        const int markerHeight = static_cast<int>(
            std::clamp(rows, 1.0, static_cast<double>(maxRows)));
        const int markerWidth = round ? 2 * markerHeight - 1 : 1;

        const int center = static_cast<int>(screenX * width);
        const int left = center - markerWidth / 2;
        const int top = (height - markerHeight) / 2;

        for (int x = 0; x < markerWidth; ++x) {
            const int column = left + x;
            if (column < 0 || column >= width || depth >= columnDepth[column]) {
                continue;
            }

            for (int y = 0; y < markerHeight; ++y) {
                const bool corner = round && markerHeight == 3
                    && (x == 0 || x == markerWidth - 1)
                    && (y == 0 || y == markerHeight - 1);
                if (corner) {
                    continue;
                }

                const int row = top + y;
                if (depth < markerDepth[row][column]) {
                    frame[row][column] = marker.symbol;
                    markerDepth[row][column] = depth;
                }
            }
        }
    }

    return frame;
}

std::vector<std::string> renderMinimap(
    const Level& level, Vec2 camera, double angle,
    const std::vector<SceneMarker>& markers)
{
    const Cell player = toCell(camera);
    if (!level.contains(player) || !std::isfinite(angle)) {
        throw std::invalid_argument("Invalid minimap camera.");
    }

    // Размер карты ограничен диапазоном координат Cell.
    constexpr auto coordinateCount = static_cast<std::size_t>(std::numeric_limits<int>::max()) + 1;
    const auto mapWidth = std::min(level.width(), coordinateCount);
    const auto mapHeight = std::min(level.height(), coordinateCount);
    const auto width = std::min(mapWidth, std::size_t{ 11 });
    const auto height = std::min(mapHeight, std::size_t{ 7 });

    const auto playerX = static_cast<std::size_t>(player.x);
    const auto playerY = static_cast<std::size_t>(player.y);

    // Центрируем окно на игроке, пока хватает места до края карты.
    const auto left = std::clamp(playerX, width / 2, mapWidth - width + width / 2) - width / 2;
    const auto top = std::clamp(playerY, height / 2, mapHeight - height + height / 2) - height / 2;

    std::vector<std::string> minimap(height, std::string(width, '.'));
    for (std::size_t y = 0; y < height; ++y) {
        for (std::size_t x = 0; x < width; ++x) {
            const Cell cell{ static_cast<int>(left + x), static_cast<int>(top + y) };
            if (level.symbolAt(cell) == '#') {
                minimap[y][x] = '#';
            }
        }
    }

    for (const SceneMarker& marker : markers) {
        const double x = marker.position.x;
        const double y = marker.position.y;
        if (x >= static_cast<double>(left) && x < static_cast<double>(left + width)
            && y >= static_cast<double>(top) && y < static_cast<double>(top + height)) {
            const Cell cell = toCell(marker.position);
            if (level.symbolAt(cell) != '#') {
                minimap[static_cast<std::size_t>(cell.y) - top]
                    [static_cast<std::size_t>(cell.x) - left] = marker.symbol;
            }
        }
    }

    const double forwardX = std::cos(angle);
    const double forwardY = std::sin(angle);
    char arrow;
    if (std::abs(forwardX) >= std::abs(forwardY)) {
        arrow = forwardX >= 0.0 ? '>' : '<';
    }
    else {
        arrow = forwardY >= 0.0 ? 'v' : '^';
    }

    minimap[playerY - top][playerX - left] = arrow;
    return minimap;
}