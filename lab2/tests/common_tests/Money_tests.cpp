#include <gtest/gtest.h>

import lab2.errors.Errors;
import lab2.common.Money;

using lab2::common::Money;

namespace errors = lab2::errors;

TEST(MoneyTest, DefaultIsZero)
{
    EXPECT_EQ(Money().kopecks(), 0);
    EXPECT_FALSE(Money().is_positive());
}

TEST(MoneyTest, FromRublesCombinesRublesAndKopecks)
{
    EXPECT_EQ(Money::from_rubles(12, 34).kopecks(), 1234);
    EXPECT_EQ(Money::from_rubles(5), Money(500));
}

TEST(MoneyTest, RejectsWrongKopecks)
{
    EXPECT_THROW(static_cast<void>(Money::from_rubles(1, 100)), errors::InvalidValueError);
    EXPECT_THROW(static_cast<void>(Money::from_rubles(1, -1)),  errors::InvalidValueError);
}

TEST(MoneyTest, RejectsAmountAboveLimit)
{
    const Money biggest(Money::MAX_KOPECKS);

    EXPECT_THROW(Money(Money::MAX_KOPECKS + 1), errors::InvalidValueError);
    EXPECT_THROW(static_cast<void>(biggest + Money(1)), errors::InvalidValueError);
    EXPECT_THROW(static_cast<void>(biggest.times(2)), errors::InvalidValueError);
    EXPECT_THROW(static_cast<void>(Money::from_rubles(Money::MAX_KOPECKS)), errors::InvalidValueError);
}

TEST(MoneyTest, AddsAndSubtracts)
{
    EXPECT_EQ(Money(150) + Money(50), Money(200));
    EXPECT_EQ(Money(50) - Money(150), Money(-100));
}

TEST(MoneyTest, PercentRoundsHalfAwayFromZero)
{
    EXPECT_EQ(Money(1000).percent(15), Money(150));
    EXPECT_EQ(Money(50).percent(1),    Money(1));
    EXPECT_EQ(Money(49).percent(1),    Money(0));
    EXPECT_EQ(Money(-50).percent(1),   Money(-1));
}

TEST(MoneyTest, PartIsFractionOfAmount)
{
    EXPECT_EQ(Money(12'000).part(20, 120), Money(2'000));
    EXPECT_THROW(static_cast<void>(Money(1).part(1, 0)),  errors::InvalidValueError);
    EXPECT_THROW(static_cast<void>(Money(1).part(-1, 2)), errors::InvalidValueError);
}

TEST(MoneyTest, ComparesByAmount)
{
    EXPECT_LT(Money(1), Money(2));
    EXPECT_GE(Money(2), Money(2));
}

TEST(MoneyTest, PrintsKopecksWithLeadingZeroAndSign)
{
    EXPECT_EQ(Money(1205).to_string(), "12.05 руб.");
    EXPECT_EQ(Money(-50).to_string(),  "-0.50 руб.");
}
