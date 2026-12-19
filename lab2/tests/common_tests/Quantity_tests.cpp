#include <gtest/gtest.h>

import lab2.common.Quantity;
import lab2.errors.Errors;

using lab2::common::Quantity;

namespace errors = lab2::errors;

TEST(QuantityTest, RejectsNegativeAndTooBig)
{
    EXPECT_THROW(Quantity(-1),                      errors::InvalidValueError);
    EXPECT_THROW(Quantity(Quantity::MAX_PACKS + 1), errors::InvalidValueError);
}

TEST(QuantityTest, AddsAndSubtracts)
{
    EXPECT_EQ(Quantity(2) + Quantity(3), Quantity(5));
    EXPECT_EQ(Quantity(5) - Quantity(3), Quantity(2));
}

TEST(QuantityTest, RejectsSubtractionBelowZero)
{
    EXPECT_THROW(static_cast<void>(Quantity(3) - Quantity(5)), errors::InvalidValueError);
}

TEST(QuantityTest, ZeroIsDefault)
{
    EXPECT_TRUE(Quantity().is_zero());
    EXPECT_FALSE(Quantity(1).is_zero());
}

TEST(QuantityTest, BoxesNeededRoundsUp)
{
    EXPECT_EQ(Quantity(10).boxes_needed(5), 2);
    EXPECT_EQ(Quantity(11).boxes_needed(5), 3);
    EXPECT_EQ(Quantity(0).boxes_needed(5),  0);
    EXPECT_THROW(static_cast<void>(Quantity(1).boxes_needed(0)), errors::InvalidValueError);
}
