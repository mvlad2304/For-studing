#include "geometry.h"

#include <gtest/gtest.h>

#include <limits>
#include <stdexcept>

//определяет клетку для положительных дробных координат
TEST(GeometryTest, MapsPositivePositionToCell)
{
    const Cell cell = toCell(Vec2{ 2.75, 4.5 });

    EXPECT_EQ(cell.x, 2);
    EXPECT_EQ(cell.y, 4);
}

//относит точную границу к клетке с соответствующим номером
TEST(GeometryTest, KeepsExactCellBoundary)
{
    const Cell cell = toCell(Vec2{ 3.0, 0.0 });

    EXPECT_EQ(cell.x, 3);
    EXPECT_EQ(cell.y, 0);
}

//округляет отрицательные координаты вниз
TEST(GeometryTest, MapsNegativePositionUsingFloor)
{
    const Cell cell = toCell(Vec2{ -0.25, -1.75 });

    EXPECT_EQ(cell.x, -1);
    EXPECT_EQ(cell.y, -2);
}

//сохраняет номер клетки на точной отрицательной границе
TEST(GeometryTest, KeepsExactNegativeCellBoundary)
{
    const Cell cell = toCell(Vec2{ -2.0, -1.0 });

    EXPECT_EQ(cell.x, -2);
    EXPECT_EQ(cell.y, -1);
}

//отклоняет координаты без конечного числового значения
TEST(GeometryTest, RejectsNonFiniteCoordinates)
{
    const double nan = std::numeric_limits<double>::quiet_NaN();
    const double infinity = std::numeric_limits<double>::infinity();

    EXPECT_THROW(toCell(Vec2{ nan, 0.0 }), std::invalid_argument);
    EXPECT_THROW(toCell(Vec2{ 0.0, infinity }), std::invalid_argument);
}

//отклоняет координаты за пределами диапазона целого типа
TEST(GeometryTest, RejectsCoordinatesOutsideIntegerRange)
{
    const double huge = std::numeric_limits<double>::max();

    EXPECT_THROW(toCell(Vec2{ huge, 0.0 }), std::out_of_range);
    EXPECT_THROW(toCell(Vec2{ 0.0, -huge }), std::out_of_range);
}