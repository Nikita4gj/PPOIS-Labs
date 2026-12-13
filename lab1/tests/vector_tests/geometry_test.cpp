#include <gtest/gtest.h>

#include <stdexcept>
#include <cmath>

import lab1.vector;

using lab1::vector::Vector;

TEST(VectorLength, EuclideanLength)
{
    EXPECT_DOUBLE_EQ(Vector(3, 4, 0).length(), 5.0);
    EXPECT_DOUBLE_EQ(Vector(1, 1, 1, 4, 5, 1).length(), 5.0);
    EXPECT_EQ       (Vector(2, 2, 2, 2, 2, 2).length(), 0.0);
}

TEST(VectorLength, CoordinateDifferenceOverflowThrows)
{
    const Vector vector(-1e308, 0, 0, 1e308, 0, 0);

    EXPECT_THROW(static_cast<void>(vector.length()), std::overflow_error);
}

TEST(VectorLength, LengthItselfOverflowThrows)
{
    const Vector vector(1.5e308, 1.5e308, 0);

    EXPECT_THROW(static_cast<void>(vector.length()), std::overflow_error);
}

TEST(VectorCosine, BasicAngles)
{
    const Vector i(1, 0, 0);

    EXPECT_DOUBLE_EQ(i.cos(Vector(5,  0, 0)),  1.0);
    EXPECT_DOUBLE_EQ(i.cos(Vector(-2, 0, 0)),  -1.0);
    EXPECT_DOUBLE_EQ(i.cos(Vector(0,  3, 0)),  0.0);
    EXPECT_DOUBLE_EQ(i.cos(Vector(0,  0, 4)),  0.0);
    EXPECT_DOUBLE_EQ(i.cos(Vector(1,  1, 0)),  std::sqrt(0.5));
}

TEST(VectorCosine, StaysWithinRangeForParallelVectors)
{
    const Vector vector(0.1, 0.2, 0.3);
    const double cosine = vector.cos(vector * 3.0);

    EXPECT_LE       (cosine, 1.0);
    EXPECT_DOUBLE_EQ(cosine, 1.0);
}

TEST(VectorCosine, ZeroVectorThrows)
{
    const Vector vector(1, 2, 3);

    EXPECT_THROW(static_cast<void>(vector.cos(Vector())), std::invalid_argument);
    EXPECT_THROW(static_cast<void>(Vector().cos(vector)), std::invalid_argument);
}
