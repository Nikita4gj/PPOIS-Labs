#include <gtest/gtest.h>

#include <stdexcept>
#include <cmath>

import test_helpers;
import lab1.vector;

using lab1::vector::Vector;

TEST(VectorAddition, AddsFreeComponentsKeepingOrigin)
{
    const Vector first(1, 1, 1, 2, 3, 4);
    const Vector second(1, 1, 1, 5, 1, 0);

    EXPECT_EQ(first + second, Vector(1, 1, 1, 6, 3, 3));

    Vector sum = first;
    sum += second;
    EXPECT_EQ(sum, first + second);
}

TEST(VectorAddition, DifferentOriginsThrowAndKeepOperand)
{
    Vector       vector(0, 0, 0, 1, 1, 1);
    const Vector before = vector;

    EXPECT_THROW(vector += Vector(1, 0, 0, 2, 2, 2), std::invalid_argument);
    EXPECT_THROW(vector += Vector(0, 1, 0, 2, 2, 2), std::invalid_argument);
    EXPECT_THROW(vector += Vector(0, 0, 1, 2, 2, 2), std::invalid_argument);
    EXPECT_EQ(vector, before);
}

TEST(VectorAddition, OverflowThrowsAndKeepsOperand)
{
    Vector       vector(1e308, 0, 0);
    const Vector before = vector;

    EXPECT_THROW(vector += Vector(1e308, 0, 0), std::overflow_error);
    EXPECT_EQ(vector, before);
}

TEST(VectorAddition, IntermediateOverflowDoesNotThrow)
{
    Vector       zero(1e308, 0, 0, 1e308, 0, 0);

    decltype(zero + zero) result;
    EXPECT_NO_THROW(result = zero + zero);

    EXPECT_EQ(result, zero);
}

TEST(VectorSubtraction, SubtractsFreeComponentsKeepingOrigin)
{
    const Vector first(1, 1, 1, 2, 3, 4);
    const Vector second(1, 1, 1, 5, 1, 0);

    EXPECT_EQ(first - second, Vector(1, 1, 1, -2, 3, 5));

    Vector difference = first;
    difference -= second;
    EXPECT_EQ(difference, first - second);
}

TEST(VectorSubtraction, DifferentOriginsThrowAndKeepOperand)
{
    Vector       vector(0, 0, 0, 1, 1, 1);
    const Vector before = vector;

    EXPECT_THROW(vector -= Vector(1, 0, 0, 2, 2, 2), std::invalid_argument);
    EXPECT_EQ(vector, before);
}

TEST(VectorSubtraction, OverflowThrowsAndKeepsOperand)
{
    Vector       vector(1e308, 0, 0);
    const Vector before = vector;

    EXPECT_THROW(vector -= Vector(-1e308, 0, 0), std::overflow_error);
    EXPECT_EQ(vector, before);
}

TEST(VectorSubtraction, IntermediateOverflowDoesNotThrow)
{
    Vector       vector(-1e308, 0, 0, 1e308, 0, 0);
    Vector       zero  (-1e308, 0, 0, -1e308, 0, 0);

    decltype(vector - zero) result;
    EXPECT_NO_THROW(result = vector - zero);

    EXPECT_EQ(result, vector);
}

TEST(VectorNegation, EqualsMultiplicationByMinusOne)
{
    const Vector vector(1, 2, 3, 4, 6, 8);

    EXPECT_EQ(-vector, vector * -1.0);
}

TEST(VectorNegation, OverflowThrows)
{
    const Vector vector(1e308, 0, 0, -1e308, 0, 0);

    EXPECT_THROW(static_cast<void>(-vector), std::overflow_error);
}

TEST(VectorScalarMultiplication, ScalesAroundOrigin)
{
    const Vector vector(1, 1, 1, 2, 3, 4);

    EXPECT_EQ(vector * 2.0, Vector(1, 1, 1, 3, 5, 7));
    EXPECT_EQ(2.0 * vector, vector * 2.0);

    Vector scaled = vector;
    scaled *= 2.0;
    EXPECT_EQ(scaled, vector * 2.0);
}

TEST(VectorScalarMultiplication, ByOneIsExactIdentity)
{
    const Vector vector(0.1, 0.2, 0.3, 0.7, 1.3, -2.9);

    EXPECT_EQ(vector * 1.0, vector);
}

TEST(VectorScalarMultiplication, ByZeroGivesZeroVectorEvenIfDifferenceOverflows)
{
    const Vector vector(-1e308, 0, 0, 1e308, 0, 0);

    EXPECT_EQ(vector * 0.0, Vector(-1e308, 0, 0, -1e308, 0, 0));
}

TEST(VectorScalarMultiplication, NonFiniteScalarThrowsAndKeepsOperand)
{
    Vector       vector(1, 2, 3);
    const Vector before = vector;

    EXPECT_THROW(vector *= infinity, std::invalid_argument);
    EXPECT_THROW(vector *= not_a_number, std::invalid_argument);
    EXPECT_EQ(vector, before);
}

TEST(VectorScalarMultiplication, OverflowThrowsAndKeepsOperand)
{
    Vector       vector(1e308, 0, 0);
    const Vector before = vector;

    EXPECT_THROW(vector *= 10.0, std::overflow_error);
    EXPECT_EQ(vector, before);
}

TEST(VectorScalarDivision, DividesAroundOrigin)
{
    const Vector vector(1, 1, 1, 3, 5, 7);

    EXPECT_EQ(vector / 2.0, Vector(1, 1, 1, 2, 3, 4));

    Vector divided = vector;
    divided /= 2.0;
    EXPECT_EQ(divided, vector / 2.0);
}

TEST(VectorScalarDivision, RoundsOnceLikePlainDivision)
{
    EXPECT_EQ((Vector(3, 0, 0) / 5.0).point(lab1::vector::EndPoint()).x, 3.0 / 5.0);
}

TEST(VectorScalarDivision, SubnormalDivisorDoesNotFalselyOverflow)
{
    const double subnormal = 1e-310;

    ASSERT_FALSE(std::isnormal(subnormal));
    ASSERT_NO_THROW(static_cast<void>(Vector(1e-300, 0, 0) / subnormal));

    EXPECT_EQ((Vector(1e-300, 0, 0) / subnormal).point(lab1::vector::EndPoint{}).x, 1e-300 / subnormal);
}

TEST(VectorScalarDivision, ZeroDivisorThrowsAndKeepsOperand)
{
    Vector       vector(1, 2, 3);
    const Vector before = vector;

    EXPECT_THROW(vector /= 0.0,  std::invalid_argument);
    EXPECT_THROW(vector /= -0.0, std::invalid_argument);
    EXPECT_EQ(vector, before);
}

TEST(VectorScalarDivision, NonFiniteDivisorThrowsAndKeepsOperand)
{
    Vector       vector(1, 2, 3);
    const Vector before = vector;

    EXPECT_THROW(vector /= infinity, std::invalid_argument);
    EXPECT_THROW(vector /= not_a_number, std::invalid_argument);
    EXPECT_EQ(vector, before);
}

TEST(VectorScalarDivision, OverflowThrowsAndKeepsOperand)
{
    Vector       vector(1e308, 0, 0);
    const Vector before = vector;

    EXPECT_THROW(vector /= 0.1, std::overflow_error);
    EXPECT_EQ(vector, before);
}
