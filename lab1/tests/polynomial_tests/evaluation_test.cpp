#include <gtest/gtest.h>

#include <stdexcept>

import lab1.polynomial;
import test_helpers;

namespace {
    using lab1::polynomial::Polynomial;
}

TEST(PolynomialEvaluation, ComputesValueAtPoint)
{
    const Polynomial polynomial{1, 0, -2};

    EXPECT_EQ(polynomial(3),   7);
    EXPECT_EQ(polynomial(-3),  7);
    EXPECT_EQ(polynomial(0),   -2);
    EXPECT_EQ(polynomial(0.5), -1.75);
}

//* На несимметричных коэффициентах видно, что степени не перепутаны местами
TEST(PolynomialEvaluation, KeepsOrderOfPowers)
{
    EXPECT_EQ((Polynomial{1, 2, 3}(10)), 123);
}

TEST(PolynomialEvaluation, ZeroPolynomialIsZeroEverywhere)
{
    EXPECT_EQ(Polynomial()(5), 0);
}

TEST(PolynomialEvaluation, NotFiniteArgumentThrows)
{
    const Polynomial polynomial{1, 2};

    EXPECT_THROW(static_cast<void>(polynomial(not_a_number)), std::invalid_argument);
    EXPECT_THROW(static_cast<void>(polynomial(infinity)),     std::invalid_argument);
}

TEST(PolynomialEvaluation, OverflowOnAnyStepThrows)
{
    EXPECT_THROW(static_cast<void>(Polynomial{1e308, 0, 0}(10)), std::overflow_error);
    EXPECT_THROW(static_cast<void>(Polynomial{1e308, 0}(10)),    std::overflow_error);
}
