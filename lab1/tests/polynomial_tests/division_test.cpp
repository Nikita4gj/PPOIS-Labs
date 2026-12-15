#include <gtest/gtest.h>

#include <string_view>
#include <stdexcept>
#include <cstddef>
#include <ostream>
#include <random>
#include <vector>

import lab1.polynomial;
import test_helpers;

namespace {
    using lab1::polynomial::Polynomial;

    //* Все многочлены записаны по убыванию степени, как на бумаге
    struct DivisionParam
    {
        std::string_view                 test_name;
        std::vector<Polynomial::coeff_t> dividend;
        std::vector<Polynomial::coeff_t> divisor;
        std::vector<Polynomial::coeff_t> quotient;
        std::vector<Polynomial::coeff_t> remainder;

        friend void PrintTo(const DivisionParam& param, std::ostream* out) { *out << param.test_name; }
    };

    class PolynomialDivisionTest : public ::testing::TestWithParam<DivisionParam> {};
}

TEST_P(PolynomialDivisionTest, GivesQuotientAndRemainder)
{
    const auto& param = GetParam();

    const Polynomial dividend(param.dividend);
    const Polynomial divisor (param.divisor);

    EXPECT_EQ(dividend / divisor, Polynomial(param.quotient));
    EXPECT_EQ(dividend % divisor, Polynomial(param.remainder));
}

INSTANTIATE_TEST_SUITE_P(Operands, PolynomialDivisionTest, ::testing::Values(
    DivisionParam{ .test_name = "WithRemainder",          .dividend = {1, -2, 0, -4},       .divisor = {1, -3},    .quotient = {1, 1, 3},    .remainder = {5}     },
    DivisionParam{ .test_name = "Exact",                  .dividend = {1, 0, -1},           .divisor = {1, 1},     .quotient = {1, -1},      .remainder = {}      },
    DivisionParam{ .test_name = "FractionalCoefficients", .dividend = {1, 0, 1},            .divisor = {2, 1},     .quotient = {0.5, -0.25}, .remainder = {1.25}  },
    DivisionParam{ .test_name = "SkippedPowers",          .dividend = {1, 0, 0, 0, 0, -1},  .divisor = {1, 0, -1}, .quotient = {1, 0, 1, 0}, .remainder = {1, -1} },
    DivisionParam{ .test_name = "ByConstant",             .dividend = {2, 4},               .divisor = {2},        .quotient = {1, 2},       .remainder = {}      },
    DivisionParam{ .test_name = "DividendShorter",        .dividend = {1, 2},               .divisor = {1, 0, 0},  .quotient = {},           .remainder = {1, 2}  },
    DivisionParam{ .test_name = "ZeroDividend",           .dividend = {},                   .divisor = {1, 2},     .quotient = {},           .remainder = {}      }
), case_name<DivisionParam>);

TEST(PolynomialDivision, ByItselfGivesOne)
{
    Polynomial quotient{1, 2, 3};
    Polynomial remainder = quotient;

    quotient  /= quotient;
    remainder %= remainder;

    EXPECT_EQ(quotient,  (Polynomial{1}));
    EXPECT_EQ(remainder, Polynomial());
}

TEST(PolynomialDivision, ByZeroThrowsAndKeepsDividend)
{
    Polynomial       polynomial{1, 2};
    const Polynomial before = polynomial;

    EXPECT_THROW(polynomial /= Polynomial(), std::invalid_argument);
    EXPECT_THROW(polynomial %= Polynomial(), std::invalid_argument);
    EXPECT_EQ(polynomial, before);
}

TEST(PolynomialDivision, QuotientOverflowThrowsAndKeepsDividend)
{
    Polynomial       polynomial{1e200, 0, 1};
    const Polynomial before = polynomial;

    EXPECT_THROW((polynomial /= Polynomial{1e-200, 1}), std::overflow_error);
    EXPECT_EQ(polynomial, before);
}

//* Частное 1e200 конечно, а остаток 0 - 1e200 * 1e200 уже нет
TEST(PolynomialDivision, RemainderOverflowThrowsAndKeepsDividend)
{
    Polynomial       polynomial{1e200, 0};
    const Polynomial before = polynomial;

    EXPECT_THROW((polynomial %= Polynomial{1, 1e200}), std::overflow_error);
    EXPECT_EQ(polynomial, before);
}

//* p = q * d + r. Из-за округления равенство приближённое, поэтому с допуском.
//* Старший коэффициент делителя 1: при маленьком старшем частное растёт, и вместе с ним погрешность
TEST(PolynomialDivision, RestoresDividendOnRandomPolynomials)
{
    constexpr int         iterations = 1000;
    constexpr std::size_t max_size   = 7;
    constexpr double      tolerance  = 1e-6;

    std::mt19937                               engine(5);
    std::uniform_real_distribution<double>     random_coefficient(-2, 2);
    std::uniform_int_distribution<std::size_t> random_size(1, max_size);

    const auto random_coefficients = [&]
    {
        std::vector<Polynomial::coeff_t> coefficients(random_size(engine));

        for(Polynomial::coeff_t& coeff : coefficients)
            coeff = random_coefficient(engine);

        return coefficients;
    };

    for(int iteration = 0; iteration < iterations; ++iteration)
    {
        std::vector<Polynomial::coeff_t> divisor_coefficients = random_coefficients();

        ASSERT_FALSE(divisor_coefficients.empty());
        divisor_coefficients.front() = 1;

        const Polynomial dividend(random_coefficients());
        const Polynomial divisor (divisor_coefficients);

        const Polynomial remainder = dividend % divisor;
        const Polynomial restored  = dividend / divisor * divisor + remainder;

        ASSERT_LT(remainder.degree(), divisor.degree());

        for(std::size_t power = 0; power < max_size; ++power)
            ASSERT_NEAR(restored[power], dividend[power], tolerance) << dividend << " на " << divisor;
    }
}
