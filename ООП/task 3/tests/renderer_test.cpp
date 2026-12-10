#include "renderer.h"

#include <gtest/gtest.h>
#include <cmath>
#include <sstream>

//рисует близкую стену выше дальней
TEST(RendererTest, DrawsNearWallTaller)
{
    std::istringstream input("########\n#PMX...#\n#......#\n########\n");
    const Level level = Level::read(input);

    const auto nearView = renderScene(level, { 5.5, 2.5 }, 0.0, 1, 12);
    const auto farView = renderScene(level, { 2.5, 2.5 }, 0.0, 1, 12);

    EXPECT_EQ(nearView.at(2), "-");
    EXPECT_EQ(farView.at(2), " ");
    EXPECT_EQ(farView.at(5), "-");
}

//учитывает поворот камеры к другой стене
TEST(RendererTest, TurnsCameraTowardOtherWall)
{
    std::istringstream input("########\n#PMX...#\n#......#\n########\n");
    const Level level = Level::read(input);
    const double rightAngle = std::acos(0.0); // 90 градусов в радианах

    const auto frame = renderScene(level, { 2.5, 2.5 }, rightAngle, 1, 8);

    // Стена в полуклетке от камеры занимает весь столбец.
    EXPECT_EQ(frame.front(), "#");
    EXPECT_EQ(frame.back(), "#");
}

//рисует вертикальные стыки боковых стен с дальней стеной
TEST(RendererTest, OutlinesWallCorners)
{
    std::istringstream input(
        "##########\n"
        "#........#\n"
        "#........#\n"
        "#........#\n"
        "##########\n"
    );
    const Level room = Level::readScene(input);

    const auto frame = renderScene(room, {2.5, 2.5}, 0.0, 9, 20);

    EXPECT_EQ(frame.at(8), "##+---+##");
    EXPECT_EQ(frame.at(9), "##|###|##");
    EXPECT_EQ(frame.at(10), "##+---+##");
}

//рисует дальнюю метку меньше и учитывает её положение справа
TEST(RendererTest, DrawsMarkerInPerspective)
{
    std::istringstream input(
        "########\n#......#\n#......#\n#......#\n########\n");
    const Level room = Level::readScene(input);
    const Vec2 camera{ 1.5, 2.5 };

    const auto nearFrame = renderScene(room, camera, 0.0, 9, 12, { {{3.5, 2.5}, '@'} });
    const auto farFrame = renderScene(room, camera, 0.0, 9, 12, { {{5.5, 3.5}, '@'} });

    EXPECT_EQ(nearFrame.at(4).at(4), '@');
    EXPECT_EQ(nearFrame.at(6).at(4), '@');
    EXPECT_EQ(farFrame.at(5).at(6), '@');
    EXPECT_NE(farFrame.at(4).at(6), '@');
}

//рисует метку перед стеной и скрывает метку за ней
TEST(RendererTest, WallHidesMarkerBehindIt)
{
    std::istringstream input(
        "########\n#......#\n#..#...#\n#......#\n########\n");
    const Level room = Level::readScene(input);
    const Vec2 camera{ 1.5, 2.5 };

    const auto inFront = renderScene(room, camera, 0.0, 9, 12, { {{2.5, 2.5}, '@'} });
    const auto behind = renderScene(room, camera, 0.0, 9, 12, { {{4.5, 2.5}, '@'} });

    EXPECT_EQ(inFront.at(6).at(4), '@');
    EXPECT_EQ(behind, renderScene(room, camera, 0.0, 9, 12));
}

//показывает ближайшую из двух меток в одном столбце
TEST(RendererTest, NearMarkerHidesFarMarker)
{
    std::istringstream input(
        "########\n#......#\n#......#\n#......#\n########\n");
    const Level room = Level::readScene(input);
    const Vec2 camera{ 1.5, 2.5 };

    const auto frame = renderScene(
        room, camera, 0.0, 9, 12, { {{3.5, 2.5}, 'A'}, {{5.5, 2.5}, 'B'} });

    EXPECT_EQ(frame.at(5).at(4), 'A');
}

//показывает стены, метку и направление взгляда
TEST(RendererTest, MinimapShowsPlayerAndMarker)
{
    std::istringstream input("######\n#....#\n#.#..#\n######\n");
    const Level room = Level::readScene(input);
    const Vec2 camera{ 1.5, 1.5 };
    const std::vector<SceneMarker> markers{ {{4.5, 1.5}, '@'} };

    const auto east = renderMinimap(room, camera, 0.0, markers);
    ASSERT_EQ(east.size(), 4u);
    EXPECT_EQ(east.at(1), "#>..@#");
    EXPECT_EQ(east.at(2), "#.#..#");

    const auto south = renderMinimap(room, camera, std::acos(0.0), markers);
    ASSERT_EQ(south.size(), 4u);
    EXPECT_EQ(south.at(1), "#v..@#");
}

//показывает участок большой карты и удерживает окно в её границах
TEST(RendererTest, MinimapClampsViewportAtMapEdge)
{
    std::istringstream input(
        "################\n"
        "#..............#\n"
        "#..............#\n"
        "#..............#\n"
        "#..............#\n"
        "#..............#\n"
        "#..............#\n"
        "#..............#\n"
        "################\n"
    );
    const Level room = Level::readScene(input);

    const auto view = renderMinimap(room, { 12.5, 6.5 }, 0.0);

    ASSERT_EQ(view.size(), 7u);
    EXPECT_EQ(view.at(4), ".......>..#");
    EXPECT_EQ(view.back(), "###########");
}

//рисует вблизи круг с пустыми углами и уменьшает его с расстоянием
TEST(RendererTest, ScalesRoundMarkerWithDepth)
{
    std::istringstream input(
        "#########\n#.......#\n#.......#\n#.......#\n#########\n");
    const Level room = Level::readScene(input);
    const Vec2 camera{1.5, 2.5};
    const auto nearFrame = renderScene(
        room, camera, 0.0, 9, 12, {{{2.0, 2.5}, '*', MarkerShape::Round}});
    const auto middleFrame = renderScene(
        room, camera, 0.0, 9, 12, {{{2.75, 2.5}, '*', MarkerShape::Round}});
    const auto farFrame = renderScene(
        room, camera, 0.0, 9, 12, {{{7.5, 2.5}, '*', MarkerShape::Round}});

    EXPECT_EQ(nearFrame.at(4).substr(3, 3), "***");
    EXPECT_EQ(nearFrame.at(5).substr(2, 5), "*****");
    EXPECT_EQ(nearFrame.at(6).substr(3, 3), "***");
    EXPECT_NE(nearFrame.at(4).at(2), '*');
    EXPECT_NE(nearFrame.at(6).at(6), '*');

    EXPECT_EQ(middleFrame.at(5).substr(3, 3), "***");
    EXPECT_EQ(middleFrame.at(6).substr(3, 3), "***");
    EXPECT_NE(middleFrame.at(5).at(2), '*');

    EXPECT_EQ(farFrame.at(5).at(4), '*');
    EXPECT_NE(farFrame.at(5).at(3), '*');
    EXPECT_NE(farFrame.at(6).at(4), '*');
}

//скрывает за стеной часть круглой метки, оставляя видимую сторону
TEST(RendererTest, WallHidesPartOfRoundMarker)
{
    std::istringstream input(
        "#########\n#.#.....#\n#.......#\n#.......#\n#########\n");
    const Level room = Level::readScene(input);
    const auto frame = renderScene(
        room, {1.5, 2.1}, 0.0, 9, 12, {{{2.3, 2.1}, '*', MarkerShape::Round}});

    EXPECT_NE(frame.at(5).at(2), '*');
    EXPECT_NE(frame.at(5).at(3), '*');
    EXPECT_EQ(frame.at(5).substr(4, 3), "***");
}

//закрывает дальней метке только занятые круглой меткой клетки
TEST(RendererTest, RoundMarkerOccludesOnlyItsOwnCells)
{
    std::istringstream input(
        "#########\n#.......#\n#.......#\n#.......#\n#########\n");
    const Level room = Level::readScene(input);
    const Vec2 camera{1.5, 2.5};
    const SceneMarker bullet{{2.0, 2.5}, '*', MarkerShape::Round};
    const SceneMarker other{{2.5, 2.5}, '@'};

    const auto frame = renderScene(room, camera, 0.0, 9, 12, {bullet, other});
    EXPECT_EQ(frame.at(3).at(4), '@');
    EXPECT_EQ(frame.at(5).at(4), '*');
    EXPECT_EQ(frame.at(8).at(4), '@');
    EXPECT_EQ(frame, renderScene(room, camera, 0.0, 9, 12, {other, bullet}));
}
