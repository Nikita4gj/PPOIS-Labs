#include <gtest/gtest.h>

#include <string_view>
#include <cstddef>
#include <ostream>
#include <sstream>
#include <random>
#include <string>
#include <vector>
#include <cmath>

import lab1.polynomial;
import test_helpers;

namespace {
    using lab1::polynomial::Polynomial;

    struct OutputParam
    {
        std::string_view                 test_name;
        std::vector<Polynomial::coeff_t> input;
        std::string_view                 expected;

        friend void PrintTo(const OutputParam& param, std::ostream* out) { *out << param.test_name; }
    };

    struct InputParam
    {
        std::string_view                 test_name;
        std::string_view                 text;
        std::vector<Polynomial::coeff_t> expected;

        friend void PrintTo(const InputParam& param, std::ostream* out) { *out << param.test_name; }
    };

    struct MalformedParam
    {
        std::string_view test_name;
        std::string_view text;

        friend void PrintTo(const MalformedParam& param, std::ostream* out) { *out << param.test_name; }
    };

    class PolynomialMalformedTest : public ::testing::TestWithParam<MalformedParam> {};
    class PolynomialInputTest     : public ::testing::TestWithParam<InputParam>     {};
    class PolynomialOutputTest    : public ::testing::TestWithParam<OutputParam>    {};
}

TEST_P(PolynomialOutputTest, WritesFormula)
{
    const auto& param = GetParam();

    std::ostringstream out;
    out << Polynomial(param.input);

    EXPECT_EQ(out.str(), param.expected);
}

INSTANTIATE_TEST_SUITE_P(Formulas, PolynomialOutputTest, ::testing::Values(
    OutputParam{ .test_name = "Zero",             .input = {},                .expected = "0"                 },
    OutputParam{ .test_name = "Constant",         .input = {5},               .expected = "5"                 },
    OutputParam{ .test_name = "ConstantOne",      .input = {-1},              .expected = "-1"                },
    OutputParam{ .test_name = "Linear",           .input = {3, 0},            .expected = "3x"                },
    OutputParam{ .test_name = "SkipsZeros",       .input = {1, 0, -2},        .expected = "x^2 - 2"           },
    OutputParam{ .test_name = "NegativeLeading",  .input = {-2, 0, 1},        .expected = "-2x^2 + 1"         },
    OutputParam{ .test_name = "UnitCoefficients", .input = {-1, 1, -1, 1},    .expected = "-x^3 + x^2 - x + 1" },
    OutputParam{ .test_name = "ShortestDouble",   .input = {0.1, 1e-05, 1e300}, .expected = "0.1x^2 + 1e-05x + 1e+300" }
), case_name<OutputParam>);

TEST_P(PolynomialInputTest, ReadsFormula)
{
    const auto& param = GetParam();

    std::istringstream in{std::string(param.text)};
    Polynomial         polynomial;

    EXPECT_TRUE(in >> polynomial);
    EXPECT_EQ(polynomial, Polynomial(param.expected));
}

INSTANTIATE_TEST_SUITE_P(Formulas, PolynomialInputTest, ::testing::Values(
    InputParam{ .test_name = "Zero",             .text = "0",                   .expected = {}                  },
    InputParam{ .test_name = "Constant",         .text = "-5",                  .expected = {-5}                },
    InputParam{ .test_name = "Quadratic",        .text = "x^2 - 2",             .expected = {1, 0, -2}          },
    InputParam{ .test_name = "NegativeLeading",  .text = "-2x^2 + x - 1",       .expected = {-2, 1, -1}         },
    InputParam{ .test_name = "WithoutSpaces",    .text = "3x^2-x+1",            .expected = {3, -1, 1}          },
    InputParam{ .test_name = "ExtraSpaces",      .text = "  x  +\t1 \r",        .expected = {1, 1}              },
    InputParam{ .test_name = "AnyOrder",         .text = "1 + x^2",             .expected = {1, 0, 1}           },
    InputParam{ .test_name = "SamePowersAdd",    .text = "x + x + 1",           .expected = {2, 1}              },
    InputParam{ .test_name = "SamePowersCancel", .text = "x^2 + 1 - x^2",       .expected = {1}                 },
    InputParam{ .test_name = "ExplicitPowers",   .text = "2x^1 + 3x^0",         .expected = {2, 3}              },
    InputParam{ .test_name = "Exponent",         .text = "1e-05x^2 + 1.5e+300", .expected = {1e-05, 0, 1.5e300} }
), case_name<InputParam>);

TEST_P(PolynomialMalformedTest, FailsAndKeepsPolynomial)
{
    std::istringstream in{std::string(GetParam().text)};
    Polynomial         polynomial{7, 7};
    const Polynomial   before = polynomial;

    EXPECT_FALSE(in >> polynomial);
    EXPECT_EQ(polynomial, before);
}

INSTANTIATE_TEST_SUITE_P(Inputs, PolynomialMalformedTest, ::testing::Values(
    MalformedParam{ .test_name = "Empty",              .text = ""                },
    MalformedParam{ .test_name = "OnlySpaces",         .text = "   \n  "         },
    MalformedParam{ .test_name = "OnlySign",           .text = "-"               },
    MalformedParam{ .test_name = "TrailingSign",       .text = "x^2 -"           },
    MalformedParam{ .test_name = "DoubleSign",         .text = "x - - 1"         },
    MalformedParam{ .test_name = "MissingSign",        .text = "1 2x"            },
    MalformedParam{ .test_name = "SpaceInsideTerm",    .text = "3 x"             },
    MalformedParam{ .test_name = "MissingPower",       .text = "x^"              },
    MalformedParam{ .test_name = "NegativePower",      .text = "x^-1"            },
    MalformedParam{ .test_name = "FractionalPower",    .text = "x^1.5"           },
    MalformedParam{ .test_name = "TooLargePower",      .text = "x^10001"         },
    MalformedParam{ .test_name = "OtherVariable",      .text = "y^2"             },
    MalformedParam{ .test_name = "Infinity",           .text = "inf"             },
    MalformedParam{ .test_name = "NumberOverflow",     .text = "1e400x"          },
    MalformedParam{ .test_name = "SamePowersOverflow", .text = "1e308x + 1e308x" }
), case_name<MalformedParam>);

TEST(PolynomialStream, EveryLineIsSeparatePolynomial)
{
    std::istringstream in("x + 1\n\n2x^2\n");
    Polynomial         first;
    Polynomial         second;

    EXPECT_TRUE(in >> first >> second);
    EXPECT_EQ(first,  (Polynomial{1, 1}));
    EXPECT_EQ(second, (Polynomial{2, 0, 0}));
}

TEST(PolynomialStream, RoundTripIsExact)
{
    constexpr int max_size   = 8;
    constexpr int iterations = 2000;

    std::mt19937                           engine(7);
    std::uniform_int_distribution<int>     random_size(0, max_size);
    std::uniform_int_distribution<int>     random_exponent(-300, 300);
    std::uniform_real_distribution<double> random_mantissa(-1, 1);

    for(int iteration = 0; iteration < iterations; ++iteration)
    {
        std::vector<Polynomial::coeff_t> coefficients(static_cast<std::size_t>(random_size(engine)));

        for(Polynomial::coeff_t& coeff : coefficients)
            coeff = std::ldexp(random_mantissa(engine), random_exponent(engine));

        const Polynomial original(coefficients);
        Polynomial       restored;

        std::stringstream stream;
        stream << original;

        ASSERT_TRUE(stream >> restored) << original;
        ASSERT_EQ(restored, original);
    }
}
