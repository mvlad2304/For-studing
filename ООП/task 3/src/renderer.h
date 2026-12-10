#pragma once

#include "level.h"
#include "scene_marker.h"

#include <string>
#include <vector>

// Возвращает строки кадра, готовые для вывода в терминал.
std::vector<std::string> renderScene(
    const Level& level, Vec2 camera, double angle, int width, int height,
    const std::vector<SceneMarker>& markers = {});

std::vector<std::string> renderMinimap(
    const Level& level, Vec2 camera, double angle,
    const std::vector<SceneMarker>& markers = {});