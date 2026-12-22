#include <gtest/gtest.h>

import lab2.warehouse.TemperatureLog;
import lab2.errors.Errors;

using lab2::warehouse::TemperatureLog;

TEST(TemperatureLogTest, EmptyLogIsNotInRange)
{
    const TemperatureLog log(2, 8);

    EXPECT_FALSE(log.is_in_range());
    EXPECT_FALSE(log.average().has_value());
}

TEST(TemperatureLogTest, RangeIsCheckedByLastReading)
{
    TemperatureLog log(2, 8);

    log.record(5);
    EXPECT_TRUE(log.is_in_range());

    log.record(12);
    EXPECT_FALSE(log.is_in_range());

    log.record(8);
    EXPECT_TRUE(log.is_in_range());
    EXPECT_EQ(log.violations_count(), 1);
}

TEST(TemperatureLogTest, AverageAndClear)
{
    TemperatureLog log(2, 8);
    log.record(4);
    log.record(6);

    ASSERT_TRUE(log.average().has_value());
    EXPECT_DOUBLE_EQ(*log.average(), 5.0);

    log.clear();
    EXPECT_FALSE(log.average().has_value());
}

TEST(TemperatureLogTest, RejectsWrongLimits)
{
    EXPECT_THROW(TemperatureLog(8, 2), lab2::errors::InvalidValueError);
}
