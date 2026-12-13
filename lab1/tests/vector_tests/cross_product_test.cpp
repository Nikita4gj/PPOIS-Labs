#include <gtest/gtest.h>

#include <stdexcept>
#include <random>

import test_helpers;
import lab1.vector;

using lab1::vector::Vector;
using lab1::vector::Point;

TEST(VectorCrossProduct, BasisVectors)
{
    const Vector i(1, 0, 0);
    const Vector j(0, 1, 0);
    const Vector k(0, 0, 1);

    EXPECT_EQ(i * j, k );
    EXPECT_EQ(j * k, i );
    EXPECT_EQ(k * i, j );
    EXPECT_EQ(j * i, -k);
}

TEST(VectorCrossProduct, ResultKeepsCommonOrigin)
{
    const Vector first(1, 1, 1, 2, 1, 1);
    const Vector second(1, 1, 1, 1, 2, 1);

    EXPECT_EQ((first * second).point(lab1::vector::StartPoint()), Point(1,1,1));
}

TEST(VectorCrossProduct, CollinearGivesZeroVector)
{
    const Vector i(1, 0, 0);

    EXPECT_EQ(i * (i * 3.0), Vector());
}

TEST(VectorCrossProduct, SelfAssignmentGivesZeroVector)
{
    Vector vector(1, 2, 3, 4, 6, 8);
    vector *= vector;

    EXPECT_EQ(vector, Vector(1, 2, 3, 1, 2, 3));
}

TEST(VectorCrossProduct, OrthogonalAndAnticommutativeOnRandomIntegers)
{
    std::mt19937                       engine(1);
    std::uniform_int_distribution<int> distribution(-1000, 1000);

    const auto random_coordinate = [&] { return static_cast<double>(distribution(engine)); };

    for(int iteration = 0; iteration < 10000; ++iteration)
    {
        const double origin_x = random_coordinate();
        const double origin_y = random_coordinate();
        const double origin_z = random_coordinate();

        const Vector first (origin_x, origin_y, origin_z, random_coordinate(), random_coordinate(), random_coordinate());
        const Vector second(origin_x, origin_y, origin_z, random_coordinate(), random_coordinate(), random_coordinate());

        const Vector product  = first * second;
        const Point  normal   = free_part(product);
        const Point  reversed = free_part(second * first);

        ASSERT_EQ(dot(normal, free_part(first)),  0.0);
        ASSERT_EQ(dot(normal, free_part(second)), 0.0);
        ASSERT_EQ(product.point(lab1::vector::StartPoint()), first.point(lab1::vector::StartPoint()));
        ASSERT_EQ(reversed, (Point{-normal.x, -normal.y, -normal.z}));
    }
}

TEST(VectorCrossProduct, DifferentOriginsThrowAndKeepOperand)
{
    Vector       vector(1, 2, 3);
    const Vector before = vector;

    EXPECT_THROW(vector *= Vector(1, 0, 0, 2, 0, 0), std::invalid_argument);
    EXPECT_EQ(vector, before);
}

TEST(VectorCrossProduct, OverflowThrowsAndKeepsOperand)
{
    Vector       vector(1e200, 1e200, 0);
    const Vector before = vector;

    EXPECT_THROW(vector *= Vector(-1e200, 1e200, 0), std::overflow_error);
    EXPECT_EQ(vector, before);
}
