#include <gtest/gtest.h>

import lab2.finance.TaxCalculator;
import lab2.errors.Errors;
import lab2.common.Money;

using lab2::finance::TaxCalculator;
using lab2::common::Money;

namespace errors = lab2::errors;

TEST(TaxCalculatorTest, VatIsTakenOutOfFullPrice)
{
    EXPECT_EQ(TaxCalculator(20, 10).vat_included_in(Money(12'000)), Money(2'000));
    EXPECT_EQ(TaxCalculator(0, 10).vat_included_in(Money(12'000)),  Money());
}

TEST(TaxCalculatorTest, LossIsNotTaxed)
{
    EXPECT_EQ(TaxCalculator(20, 10).profit_tax(Money(1'000)),  Money(100));
    EXPECT_EQ(TaxCalculator(20, 10).profit_tax(Money(-1'000)), Money());
}

TEST(TaxCalculatorTest, RejectsWrongRates)
{
    EXPECT_THROW(TaxCalculator(101, 10), errors::InvalidValueError);
    EXPECT_THROW(TaxCalculator(20, -1),  errors::InvalidValueError);
}
