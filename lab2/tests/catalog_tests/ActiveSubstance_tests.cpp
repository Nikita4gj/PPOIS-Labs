#include <gtest/gtest.h>

import lab2.catalog.ActiveSubstance;
import lab2.errors.Errors;

using lab2::catalog::ActiveSubstance;

namespace errors = lab2::errors;

TEST(ActiveSubstanceTest, RejectsEmptyNameAndZeroDose)
{
    EXPECT_THROW(ActiveSubstance("", 500),            errors::InvalidValueError);
    EXPECT_THROW(ActiveSubstance("Paracetamol", 0),   errors::InvalidValueError);
}

TEST(ActiveSubstanceTest, SameOnlyWhenNameAndDoseMatch)
{
    const ActiveSubstance substance("Paracetamol", 500);

    EXPECT_TRUE(substance.is_same_as(ActiveSubstance("Paracetamol", 500)));
    EXPECT_FALSE(substance.is_same_as(ActiveSubstance("Paracetamol", 200)));
    EXPECT_FALSE(substance.is_same_as(ActiveSubstance("Ibuprofen", 500)));
}

TEST(ActiveSubstanceTest, PrintsNameAndDose)
{
    EXPECT_EQ(ActiveSubstance("Paracetamol", 500).to_string(), "Paracetamol 500 мг");
}
