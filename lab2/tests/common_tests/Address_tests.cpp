#include <gtest/gtest.h>

import lab2.common.Address;
import lab2.errors.Errors;

using lab2::common::Address;

namespace errors = lab2::errors;

TEST(AddressTest, RejectsMissingPart)
{
    EXPECT_THROW(Address("", "Ленина", "1", "220000"),     errors::InvalidValueError);
    EXPECT_THROW(Address("Минск", "", "1", "220000"),      errors::InvalidValueError);
    EXPECT_THROW(Address("Минск", "Ленина", "", "220000"), errors::InvalidValueError);
    EXPECT_THROW(Address("Минск", "Ленина", "1", ""),      errors::InvalidValueError);
}

TEST(AddressTest, SameCityIgnoresStreet)
{
    const Address first ("Минск", "Ленина",    "1", "220000");
    const Address second("Минск", "Сурганова", "5", "220100");
    const Address other ("Брест", "Ленина",    "1", "224000");

    EXPECT_TRUE(first.is_same_city(second));
    EXPECT_FALSE(first.is_same_city(other));
}

TEST(AddressTest, PrintsAllParts)
{
    EXPECT_EQ(Address("Минск", "Ленина", "1", "220000").to_string(), "220000, г. Минск, ул. Ленина, д. 1");
}
