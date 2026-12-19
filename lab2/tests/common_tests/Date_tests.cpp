#include <gtest/gtest.h>

import lab2.errors.Errors;
import lab2.common.Money;
import lab2.common.Date;

using lab2::common::Date;

namespace errors = lab2::errors;

TEST(DateTest, RejectsDateOutsideCalendar)
{
    EXPECT_THROW(Date(2026, 2, 30), errors::InvalidValueError);
    EXPECT_THROW(Date(2026, 13, 1), errors::InvalidValueError);
}

TEST(DateTest, AcceptsLeapDay)
{
    EXPECT_NO_THROW(Date(2028, 2, 29));
    EXPECT_THROW(Date(2027, 2, 29), errors::InvalidValueError);
}

TEST(DateTest, PlusDaysCrossesMonthAndYear)
{
    EXPECT_EQ(Date(2026, 12, 25).plus_days(10), Date(2027, 1, 4));
    EXPECT_EQ(Date(2026, 3, 1).plus_days(-1),   Date(2026, 2, 28));
}

TEST(DateTest, DaysUntilIsNegativeForPast)
{
    const Date date(2026, 6, 15);

    EXPECT_EQ(date.days_until(Date(2026, 6, 20)), 5);
    EXPECT_EQ(date.days_until(Date(2026, 6, 10)), -5);
}

TEST(DateTest, ComparesByCalendar)
{
    EXPECT_LT(Date(2026, 1, 31), Date(2026, 2, 1));
    EXPECT_GT(Date(2027, 1, 1),  Date(2026, 12, 31));
}

TEST(DateTest, PrintsDayMonthYear)
{
    EXPECT_EQ(Date(2026, 6, 5).to_string(), "05.06.2026");
}

TEST(IsPercentTest, AcceptsOnlyZeroToHundred)
{
    EXPECT_TRUE(lab2::common::is_percent(0));
    EXPECT_TRUE(lab2::common::is_percent(100));
    EXPECT_FALSE(lab2::common::is_percent(-1));
    EXPECT_FALSE(lab2::common::is_percent(101));
}
