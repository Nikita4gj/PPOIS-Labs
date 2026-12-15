#include <gtest/gtest.h>

#include <string_view>
#include <stdexcept>
#include <cstddef>
#include <ostream>
#include <string>
#include <vector>

import lab1.polynomial;
import test_helpers;

namespace {
    using lab1::polynomial::Polynomial;

    //* Вход идёт по убыванию степени, как на бумаге, а expected_coeffs по индексу:
    //* expected_coeffs[i] это коэффициент при x^i
    struct ConstructionParam
    {
        std::string_view                 test_name;
        std::vector<Polynomial::coeff_t> input;
        std::vector<Polynomial::coeff_t> expected_coeffs;

        //* Без PrintTo gtest печатает байты структуры, и они попадают в имя теста в ctest
        friend void PrintTo(const ConstructionParam& param, std::ostream* out) { *out << param.test_name; }
    };

    struct ConstructionThrowsParam
    {
        std::string_view                 test_name;
        std::vector<Polynomial::coeff_t> input;

        friend void PrintTo(const ConstructionThrowsParam& param, std::ostream* out) { *out << param.test_name; }
    };

    class PolynomialConstructionTest       : public ::testing::TestWithParam<ConstructionParam>       {};
    class PolynomialConstructionThrowsTest : public ::testing::TestWithParam<ConstructionThrowsParam> {};
}

TEST_P(PolynomialConstructionTest, StoresCoefficientsByPower)
{
    const auto& param = GetParam();

    const Polynomial polynomial(param.input);

    for(std::size_t i = 0; i < param.expected_coeffs.size(); ++i)
        EXPECT_EQ(polynomial[i], param.expected_coeffs[i]) << "степень " << i;

    EXPECT_EQ(polynomial[param.expected_coeffs.size()], 0) << "за старшим коэффициентом должен быть 0";
}

INSTANTIATE_TEST_SUITE_P(Inputs, PolynomialConstructionTest, ::testing::Values(
    ConstructionParam{ .test_name = "Quadratic",    .input = {1, 0, -2}, .expected_coeffs = {-2, 0, 1} },
    ConstructionParam{ .test_name = "LeadingZeros", .input = {0, 0, 5},  .expected_coeffs = {5}        },
    ConstructionParam{ .test_name = "OnlyZeros",    .input = {0, 0},     .expected_coeffs = {}         },
    ConstructionParam{ .test_name = "Empty",        .input = {},         .expected_coeffs = {}         }
), case_name<ConstructionParam>);

TEST_P(PolynomialConstructionThrowsTest, RejectsNotFiniteCoefficient)
{
    EXPECT_THROW(static_cast<void>(Polynomial(GetParam().input)), std::invalid_argument);
}

INSTANTIATE_TEST_SUITE_P(Inputs, PolynomialConstructionThrowsTest, ::testing::Values(
    ConstructionThrowsParam{ .test_name = "OnlyNaN",          .input = {not_a_number}       },
    ConstructionThrowsParam{ .test_name = "LeadingNaN",       .input = {not_a_number, 1}    },
    ConstructionThrowsParam{ .test_name = "NaNAfterZero",     .input = {0, not_a_number, 1} },
    ConstructionThrowsParam{ .test_name = "NaNInMiddle",      .input = {1, not_a_number, 2} },
    ConstructionThrowsParam{ .test_name = "Infinity",         .input = {1, infinity}        },
    ConstructionThrowsParam{ .test_name = "NegativeInfinity", .input = {1, -infinity}       }
), case_name<ConstructionThrowsParam>);
