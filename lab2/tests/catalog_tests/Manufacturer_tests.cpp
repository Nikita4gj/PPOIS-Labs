#include <gtest/gtest.h>

import lab2.catalog.Manufacturer;
import lab2.errors.Errors;
import lab2.test_data;

using lab2::catalog::Manufacturer;

namespace errors = lab2::errors;
namespace test   = lab2::test;

TEST(ManufacturerTest, RejectsEmptyNameOrCountry)
{
    EXPECT_THROW(Manufacturer("", "Беларусь", test::contacts(), test::today()), errors::InvalidValueError);
    EXPECT_THROW(Manufacturer("Завод", "", test::contacts(), test::today()),    errors::InvalidValueError);
}

TEST(ManufacturerTest, DomesticMeansBelarus)
{
    EXPECT_TRUE(Manufacturer("Завод", "Беларусь", test::contacts(), test::today()).is_domestic());
    EXPECT_FALSE(Manufacturer("Bayer", "Германия", test::contacts(), test::today()).is_domestic());
}

TEST(ManufacturerTest, GmpIsValidThroughLastDay)
{
    const Manufacturer manufacturer("Завод", "Беларусь", test::contacts(), test::today());

    EXPECT_EQ(manufacturer.name(), "Завод");
    EXPECT_EQ(manufacturer.contacts().person(), "Анна Ковалёва");
    EXPECT_TRUE(manufacturer.has_valid_gmp(test::today()));
    EXPECT_FALSE(manufacturer.has_valid_gmp(test::today().plus_days(1)));
}

TEST(ManufacturerTest, RenewGmpOnlyForward)
{
    Manufacturer manufacturer("Завод", "Беларусь", test::contacts(), test::today());

    EXPECT_THROW(manufacturer.renew_gmp(test::today()), errors::InvalidValueError);

    manufacturer.renew_gmp(test::today().plus_days(10));
    EXPECT_TRUE(manufacturer.has_valid_gmp(test::today().plus_days(10)));
}
