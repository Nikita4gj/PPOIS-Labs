#include <gtest/gtest.h>

import lab2.common.DatePeriod;
import lab2.errors.Errors;
import lab2.common.Date;

using lab2::common::DatePeriod;
using lab2::common::Date;

namespace errors = lab2::errors;

TEST(DatePeriodTest, RejectsEndBeforeStart)
{
    EXPECT_THROW(DatePeriod(Date(2026, 2, 1), Date(2026, 1, 1)), errors::InvalidValueError);
}

TEST(DatePeriodTest, ContainsBothEnds)
{
    const DatePeriod january(Date(2026, 1, 1), Date(2026, 1, 31));

    EXPECT_TRUE(january.contains(Date(2026, 1, 1)));
    EXPECT_TRUE(january.contains(Date(2026, 1, 31)));
    EXPECT_FALSE(january.contains(Date(2025, 12, 31)));
    EXPECT_FALSE(january.contains(Date(2026, 2, 1)));
}

TEST(DatePeriodTest, DaysLeftIsNegativeAfterEnd)
{
    const DatePeriod january(Date(2026, 1, 1), Date(2026, 1, 31));

    EXPECT_EQ(january.days_left(Date(2026, 1, 21)), 10);
    EXPECT_EQ(january.days_left(Date(2026, 2, 1)),  -1);
}

TEST(DatePeriodTest, ProlongMovesOnlyEnd)
{
    DatePeriod period(Date(2026, 1, 1), Date(2026, 1, 31));

    period.prolong(1);

    EXPECT_EQ(period.from(), Date(2026, 1, 1));
    EXPECT_EQ(period.to(),   Date(2026, 2, 1));
    EXPECT_THROW(period.prolong(0), errors::InvalidValueError);
}
