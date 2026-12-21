#include <gtest/gtest.h>

import lab2.clients.ClientRegistry;
import lab2.errors.Errors;
import lab2.common.Money;
import lab2.test_data;

using lab2::clients::ClientRegistry;
using lab2::common::Money;

namespace errors = lab2::errors;
namespace test   = lab2::test;

TEST(ClientRegistryTest, FindsRegisteredClient)
{
    ClientRegistry registry;
    registry.add(test::make_pharmacy("A"));

    EXPECT_TRUE(registry.contains("A"));
    EXPECT_EQ(registry.find("A").id(), "A");
    EXPECT_EQ(registry.clients().size(), 1U);
}

TEST(ClientRegistryTest, RejectsUnknownDuplicateAndEmpty)
{
    ClientRegistry registry;
    registry.add(test::make_pharmacy("A"));

    EXPECT_THROW(static_cast<void>(registry.find("B")), errors::NotFoundError);
    EXPECT_THROW(registry.add(test::make_pharmacy("A")), errors::DuplicateError);
    EXPECT_THROW(registry.add(nullptr),                  errors::InvalidValueError);
}

TEST(ClientRegistryTest, SumsDebts)
{
    ClientRegistry registry;
    registry.add(test::make_pharmacy("A"));
    registry.add(test::make_pharmacy("B"));

    registry.find("A").take_credit(Money(100));
    registry.find("B").take_credit(Money(50));

    EXPECT_EQ(registry.total_debt(), Money(150));
}

TEST(ClientRegistryTest, ListsExpiringContracts)
{
    ClientRegistry registry;
    registry.add(test::make_pharmacy("A"));

    EXPECT_TRUE(registry.with_expiring_contracts(test::today(), 30).empty());
    EXPECT_EQ(registry.with_expiring_contracts(test::today(), test::LONG_LIFE_DAYS).size(), 1U);
}
