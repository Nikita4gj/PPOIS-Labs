#include <gtest/gtest.h>

#include <cstdint>
#include <cstring>
#include <sstream>
#include <random>
#include <string>
#include <cmath>

import test_helpers;
import lab1.vector;

using lab1::vector::Vector;
using lab1::vector::Point;

TEST(VectorStream, WritesStartThenEnd)
{
    std::ostringstream out;
    out << Vector(0.1, -0.0, 1e300, 2.5, 1, -3);

    EXPECT_EQ(out.str(), "(0.1, -0, 1e+300) (2.5, 1, -3)");
}

TEST(VectorStream, RoundTripIsExactForArbitraryDoubles)
{
    std::mt19937_64                         engine(7);
    std::uniform_int_distribution<uint64_t> random_bits;

    const auto random_finite_double = [&]
    {
        double value = not_a_number;

        while(!std::isfinite(value))
        {
            const uint64_t raw_bits = random_bits(engine);
            std::memcpy(&value, &raw_bits, sizeof value);
        }

        return value;
    };

    for(int iteration = 0; iteration < 10000; ++iteration)
    {
        const Vector original(random_finite_double(), random_finite_double(), random_finite_double(), 
                                random_finite_double(), random_finite_double(), random_finite_double());

        std::stringstream stream;
        stream << original;

        Vector restored;
        stream >> restored;

        ASSERT_TRUE(stream);
        ASSERT_EQ(restored, original);
    }
}

TEST(VectorStream, ReadsTwoPoints)
{
    std::istringstream in("(1, 2, 3) (4, 5, 6)");
    Vector             vector;

    EXPECT_TRUE(in >> vector);
    EXPECT_EQ(vector, Vector(1, 2, 3, 4, 5, 6));
}

TEST(VectorStream, ReadsOnePointAsEnd)
{
    std::istringstream in("(1, 2, 3)");
    Vector             vector;

    EXPECT_TRUE(in >> vector);
    EXPECT_EQ(vector, Vector(1, 2, 3));
}

TEST(VectorStream, OnePointFollowedByNewlineIsStillOnePoint)
{
    std::istringstream in("(1, 2, 3)\n");
    Vector             vector;

    EXPECT_TRUE(in >> vector);
    EXPECT_EQ(vector, Vector(1, 2, 3));
}

TEST(VectorStream, ToleratesWhitespace)
{
    std::istringstream in("  ( 1 , 2 , 3 )\t( 4 , 5 , 6 )");
    Vector             vector;

    EXPECT_TRUE(in >> vector);
    EXPECT_EQ(vector, Vector(1, 2, 3, 4, 5, 6));
}

TEST(VectorStream, LinesWithOnePointEachAreSeparateVectors)
{
    std::istringstream in("(1, 2, 3)\n(9, 9, 9)\n");
    Vector             first;
    Vector             second;

    EXPECT_TRUE(in >> first >> second);
    EXPECT_EQ(first,  Vector(1, 2, 3));
    EXPECT_EQ(second, Vector(9, 9, 9));
}

TEST(VectorStream, ReadsSeveralVectorsInARow)
{
    std::istringstream in("(0, 0, 0) (1, 0, 0) (0, 0, 0) (0, 2, 0)");
    Vector             first;
    Vector             second;

    EXPECT_TRUE(in >> first >> second);
    EXPECT_EQ(first, Vector(1, 0, 0));
    EXPECT_EQ(second, Vector(0, 2, 0));
}

TEST(VectorStream, BrokenSecondPointFallsBackToFirstAndLeavesRest)
{
    std::istringstream in("(1, 2, 3) (4, x, 6)");
    Vector             vector;

    EXPECT_TRUE(in >> vector);
    EXPECT_EQ(vector, Vector(1, 2, 3));

    std::string rest;
    std::getline(in, rest);
    EXPECT_EQ(rest, "x, 6)");
}

TEST(VectorStream, TruncatedSecondPointFallsBackToFirst)
{
    std::istringstream in("(1, 2, 3) (4, 5");
    Vector             vector;

    EXPECT_TRUE(in >> vector);
    EXPECT_EQ(vector, Vector(1, 2, 3));
}

class VectorStreamMalformed : public testing::TestWithParam<std::string> {};

TEST_P(VectorStreamMalformed, FailsAndKeepsVector)
{
    std::istringstream in(GetParam());
    Vector             vector(Point{7, 7, 7});
    const Vector       before = vector;

    EXPECT_FALSE(in >> vector);
    EXPECT_EQ(vector, before);
}

INSTANTIATE_TEST_SUITE_P(Inputs, VectorStreamMalformed, testing::Values(
    "",
    "1 2 3 4 5 6",
    "(1, 2, x)",
    "(1, x, 3)",
    "(1, 2, 3",
    "(1; 2; 3)",
    "(1, 2) (3, 4, 5)",
    "(inf, 0, 0)",
    "(nan, 0, 0)",
    "(1e400, 0, 0)"
));
