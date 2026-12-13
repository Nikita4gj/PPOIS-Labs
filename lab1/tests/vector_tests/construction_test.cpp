#include <gtest/gtest.h>

#include <stdexcept>

import test_helpers;
import lab1.vector;

using lab1::vector::Vector;
using lab1::vector::Point;

TEST(VectorConstruction, DefaultIsZeroAtOrigin)
{
    const Vector vector;

    EXPECT_EQ(vector.point(lab1::vector::StartPoint()), (Point{0, 0, 0}));
    EXPECT_EQ(vector.point(lab1::vector::EndPoint()),   (Point{0, 0, 0}));
}

TEST(VectorConstruction, FromEndStartsAtOrigin)
{
    const Vector vector(1, 2, 3);

    EXPECT_EQ(vector.point(lab1::vector::StartPoint()), (Point{0, 0, 0}));
    EXPECT_EQ(vector.point(lab1::vector::EndPoint()),   (Point{1, 2, 3}));
}

TEST(VectorConstruction, FromStartAndEnd)
{
    const Vector vector(1, 2, 3, 4, 5, 6);

    EXPECT_EQ(vector.point(lab1::vector::StartPoint()), (Point{1, 2, 3}));
    EXPECT_EQ(vector.point(lab1::vector::EndPoint()),   (Point{4, 5, 6}));
}

TEST(VectorConstruction, PointConstructorsMatchDoubleOnes)
{
    EXPECT_EQ(Vector(Point{1, 2, 3}), Vector(1, 2, 3));
    EXPECT_EQ(Vector(Point{1, 2, 3}, Point{4, 5, 6}), 
                Vector(1, 2, 3, 4, 5, 6));
}

TEST(VectorConstruction, RejectsNonFiniteCoordinates)
{
    EXPECT_THROW(Vector(infinity, 0, 0),     std::invalid_argument);
    EXPECT_THROW(Vector(0, not_a_number, 0), std::invalid_argument);

    EXPECT_THROW(Vector(0, 0, -infinity, 1, 1, 1),    std::invalid_argument);
    EXPECT_THROW(Vector(0, 0, 0, 1, 1, not_a_number), std::invalid_argument);

    EXPECT_THROW(Vector(Point{infinity, 0, 0}),      std::invalid_argument);
}

TEST(VectorPoint, SelectorCanBeStoredAndChosenAtRuntime)
{
    const Vector vector(1, 2, 3, 4, 5, 6);

    const lab1::vector::PointSelector chosen = lab1::vector::EndPoint();

    EXPECT_EQ(vector.point(chosen), (Point{4, 5, 6}));
}
