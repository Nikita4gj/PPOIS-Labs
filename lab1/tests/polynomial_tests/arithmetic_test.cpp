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
    struct AdditiveParam
    {
        std::string_view                 test_name;
        std::vector<Polynomial::coeff_t> first;
        std::vector<Polynomial::coeff_t> second;
        std::vector<Polynomial::coeff_t> sum;
        std::vector<Polynomial::coeff_t> difference;

        friend void PrintTo(const AdditiveParam& param, std::ostream* out) { *out << param.test_name; }
    };

    struct ProductParam
    {
        std::string_view                 test_name;
        std::vector<Polynomial::coeff_t> first;
        std::vector<Polynomial::coeff_t> second;
        std::vector<Polynomial::coeff_t> product;

        friend void PrintTo(const ProductParam& param, std::ostream* out) { *out << param.test_name; }
    };

    class PolynomialMultiplicationTest : public ::testing::TestWithParam<ProductParam>  {};
    class PolynomialAdditiveTest       : public ::testing::TestWithParam<AdditiveParam> {};

    //* Небольшие целые коэффициенты: арифметика double над ними точная, можно сравнивать без допуска
    Polynomial random_polynomial(std::mt19937& engine)
    {
        std::uniform_int_distribution<std::size_t> random_size(0, 6);
        std::uniform_int_distribution<int>         random_coefficient(-9, 9);

        std::vector<Polynomial::coeff_t> coefficients(random_size(engine));

        for(Polynomial::coeff_t& coeff : coefficients)
            coeff = random_coefficient(engine);

        return Polynomial(coefficients);
    }
}

TEST_P(PolynomialAdditiveTest, Adds)
{
    const auto& param = GetParam();

    const Polynomial first (param.first);
    const Polynomial second(param.second);

    Polynomial polynomial = first;
    polynomial += second;

    EXPECT_EQ(polynomial,     Polynomial(param.sum));
    EXPECT_EQ(first + second, Polynomial(param.sum));
}

TEST_P(PolynomialAdditiveTest, Subtracts)
{
    const auto& param = GetParam();

    const Polynomial first (param.first);
    const Polynomial second(param.second);

    Polynomial polynomial = first;
    polynomial -= second;

    EXPECT_EQ(polynomial,     Polynomial(param.difference));
    EXPECT_EQ(first - second, Polynomial(param.difference));
}

INSTANTIATE_TEST_SUITE_P(Operands, PolynomialAdditiveTest, ::testing::Values(
    AdditiveParam{ .test_name = "SameDegree",     .first = {1, 2},       .second = {3, 4},       .sum = {4, 6},       .difference = {-2, -2}      },
    AdditiveParam{ .test_name = "FirstLonger",    .first = {1, 0, 0, 5}, .second = {1, 2},       .sum = {1, 0, 1, 7}, .difference = {1, 0, -1, 3}  },
    AdditiveParam{ .test_name = "SecondLonger",   .first = {1, 2},       .second = {1, 0, 0, 5}, .sum = {1, 0, 1, 7}, .difference = {-1, 0, 1, -3} },
    AdditiveParam{ .test_name = "LeadingCancels", .first = {1, 2},       .second = {-1, 3},      .sum = {5},          .difference = {2, -1}       },
    AdditiveParam{ .test_name = "SecondZero",     .first = {1, 2},       .second = {},           .sum = {1, 2},       .difference = {1, 2}        },
    AdditiveParam{ .test_name = "FirstZero",      .first = {},           .second = {1, 2},       .sum = {1, 2},       .difference = {-1, -2}      }
), case_name<AdditiveParam>);

TEST(PolynomialAddition, WithItselfDoublesCoefficients)
{
    Polynomial polynomial{1, 2};

    polynomial += polynomial;

    EXPECT_EQ(polynomial, (Polynomial{2, 4}));
}

TEST(PolynomialAddition, OverflowThrowsAndKeepsOperand)
{
    Polynomial       polynomial{1e308, 1};
    const Polynomial before = polynomial;

    EXPECT_THROW(polynomial += before, std::overflow_error);
    EXPECT_EQ(polynomial, before);
}

TEST(PolynomialSubtraction, OfItselfGivesZeroPolynomial)
{
    Polynomial       polynomial{1, 2, 3};
    const Polynomial same = polynomial;

    polynomial -= same;

    EXPECT_EQ(polynomial, Polynomial());
}

TEST(PolynomialSubtraction, OverflowThrowsAndKeepsOperand)
{
    Polynomial       polynomial{1e308, 1};
    const Polynomial before = polynomial;

    EXPECT_THROW((polynomial -= Polynomial{-1e308, 0}), std::overflow_error);
    EXPECT_EQ(polynomial, before);
}

TEST_P(PolynomialMultiplicationTest, MultipliesInBothOrders)
{
    const auto& param = GetParam();

    const Polynomial first (param.first);
    const Polynomial second(param.second);

    EXPECT_EQ(first * second, Polynomial(param.product));
    EXPECT_EQ(second * first, Polynomial(param.product));
}

INSTANTIATE_TEST_SUITE_P(Operands, PolynomialMultiplicationTest, ::testing::Values(
    ProductParam{ .test_name = "MiddleTermCancels", .first = {1, 1},    .second = {1, -1},   .product = {1, 0, -1}      },
    ProductParam{ .test_name = "DifferentDegrees",  .first = {1, 2, 3}, .second = {4, 5},    .product = {4, 13, 22, 15} },
    ProductParam{ .test_name = "ByConstant",        .first = {1, 2, 3}, .second = {2},       .product = {2, 4, 6}       },
    ProductParam{ .test_name = "ByPowerOfX",        .first = {1, 2},    .second = {1, 0, 0}, .product = {1, 2, 0, 0}    },
    ProductParam{ .test_name = "ByZero",            .first = {1, 2},    .second = {},        .product = {}              },
    ProductParam{ .test_name = "ZeroByZero",        .first = {},        .second = {},        .product = {}              }
), case_name<ProductParam>);

TEST(PolynomialMultiplication, ByItselfGivesSquare)
{
    Polynomial polynomial{1, 2, 3};

    polynomial *= polynomial;

    EXPECT_EQ(polynomial, (Polynomial{1, 4, 10, 12, 9}));
}

TEST(PolynomialMultiplication, OverflowThrowsAndKeepsOperand)
{
    Polynomial       polynomial{1e200, 1};
    const Polynomial before = polynomial;

    EXPECT_THROW(polynomial *= before, std::overflow_error);
    EXPECT_EQ(polynomial, before);
}

//* 1e-200 * 1e-200 в double это ровно 0: старший ноль не должен остаться
TEST(PolynomialMultiplication, UnderflowOfLeadingLowersDegree)
{
    const Polynomial polynomial{1e-200, 1};

    const Polynomial square = polynomial * polynomial;

    EXPECT_EQ(square, (Polynomial{2e-200, 1}));
    EXPECT_EQ(square.degree(), 1);
}

TEST(PolynomialMultiplication, AlgebraicPropertiesOnRandomPolynomials)
{
    constexpr int iterations = 1000;

    std::mt19937 engine(3);

    for(int iteration = 0; iteration < iterations; ++iteration)
    {
        const Polynomial first  = random_polynomial(engine);
        const Polynomial second = random_polynomial(engine);
        const Polynomial third  = random_polynomial(engine);

        const Polynomial product = first * second;

        ASSERT_EQ(product.degree(), first.degree() + second.degree());
        ASSERT_EQ((product * third), (first * (second * third)));
        ASSERT_EQ((first * (second + third)), (product + (first * third)));
    }
}
