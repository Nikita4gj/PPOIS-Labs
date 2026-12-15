#include <gtest/gtest.h>

#include <stdexcept>

import lab1.polynomial;
import test_helpers;

namespace {
    using lab1::polynomial::Polynomial;
}

TEST(PolynomialDegree, IsIndexOfLeadingCoefficient)
{
    EXPECT_EQ((Polynomial{1, 0, -2}.degree()), 2);
    EXPECT_EQ((Polynomial{0, 0, 5}.degree()),  0);
}

TEST(PolynomialDegree, OfZeroPolynomialIsMinusInfinity)
{
    EXPECT_EQ(Polynomial().degree(),       -infinity);
    EXPECT_EQ((Polynomial{0, 0}.degree()), -infinity);
}

TEST(PolynomialCoefficient, ReadsZeroBeyondDegreeWithoutExtending)
{
    Polynomial polynomial{1, 0, -2};

    EXPECT_EQ(polynomial[0],   -2);
    EXPECT_EQ(polynomial[100], 0);
    EXPECT_EQ(polynomial.degree(), 2);
}

TEST(PolynomialCoefficient, WritesExistingCoefficient)
{
    Polynomial polynomial{1, 0, -2};

    polynomial[1] = 7;

    EXPECT_EQ(polynomial, (Polynomial{1, 7, -2}));
}

TEST(PolynomialCoefficient, WriteBeyondDegreeFillsGapWithZeros)
{
    Polynomial polynomial{1};

    polynomial[3] = 5;

    EXPECT_EQ(polynomial, (Polynomial{5, 0, 0, 1}));
}

TEST(PolynomialCoefficient, WritingZeroBeyondDegreeChangesNothing)
{
    Polynomial polynomial{1, 2};

    polynomial[10] = 0;

    EXPECT_EQ(polynomial, (Polynomial{1, 2}));
}

//* Под старшим коэффициентом уже стоит ноль, поэтому отрезать нужно два элемента, а не один
TEST(PolynomialCoefficient, ZeroInLeadingDropsAllLeadingZeros)
{
    Polynomial polynomial{1, 0, -2};

    polynomial[2] = 0;

    EXPECT_EQ(polynomial.degree(), 0);
    EXPECT_EQ(polynomial, (Polynomial{-2}));
}

TEST(PolynomialCoefficient, ZeroInOnlyCoefficientGivesZeroPolynomial)
{
    Polynomial polynomial{3};

    polynomial[0] = 0;

    EXPECT_EQ(polynomial, Polynomial());
}

TEST(PolynomialCoefficient, AssignsValueOfAnotherCoefficient)
{
    Polynomial polynomial{1, 0, -2};

    polynomial[1] = polynomial[0];
    polynomial[0] = 9;

    EXPECT_EQ(polynomial, (Polynomial{1, -2, 9}));
}

TEST(PolynomialCoefficient, CompoundAssignment)
{
    Polynomial polynomial{1, 2};

    polynomial[0] += 3;
    polynomial[1] -= 1;
    polynomial[2] += 4;

    EXPECT_EQ(polynomial, (Polynomial{4, 0, 5}));
}

TEST(PolynomialCoefficient, NotFiniteValueThrowsAndKeepsPolynomial)
{
    Polynomial       polynomial{1e308, 2};
    const Polynomial before = polynomial;

    EXPECT_THROW(polynomial[0]  = not_a_number, std::invalid_argument);
    EXPECT_THROW(polynomial[10] = infinity,     std::invalid_argument);
    EXPECT_THROW(polynomial[1] += 1e308,        std::invalid_argument);
    EXPECT_EQ(polynomial, before);
}
