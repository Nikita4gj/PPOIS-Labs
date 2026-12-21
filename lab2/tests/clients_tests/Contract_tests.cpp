#include <gtest/gtest.h>

import lab2.clients.Contract;
import lab2.errors.Errors;
import lab2.test_data;

using lab2::clients::Contract;

namespace errors = lab2::errors;
namespace test   = lab2::test;

TEST(ContractTest, IsActiveWithinPeriod)
{
    const Contract contract("Д-1", test::period_ending_in(10), 5);

    EXPECT_EQ(contract.number(), "Д-1");
    EXPECT_EQ(contract.discount_percent(), 5);
    EXPECT_TRUE(contract.is_active(test::today().plus_days(10)));
    EXPECT_FALSE(contract.is_active(test::today().plus_days(11)));
}

TEST(ContractTest, TerminatedContractIsNotActive)
{
    Contract contract("Д-1", test::period_ending_in(10), 5);

    contract.terminate();

    EXPECT_FALSE(contract.is_active(test::today()));
    EXPECT_THROW(contract.terminate(), errors::InvalidStateError);
    EXPECT_THROW(contract.prolong(5),  errors::InvalidStateError);
}

TEST(ContractTest, ExpiringSoonDependsOnDaysLeft)
{
    Contract contract("Д-1", test::period_ending_in(10), 5);

    EXPECT_TRUE(contract.is_expiring_soon(test::today(), 10));
    EXPECT_FALSE(contract.is_expiring_soon(test::today(), 9));

    contract.prolong(20);
    EXPECT_FALSE(contract.is_expiring_soon(test::today(), 10));
}

TEST(ContractTest, RejectsWrongDiscountAndEmptyNumber)
{
    EXPECT_THROW(Contract("Д-1", test::period_ending_in(10), 101), errors::InvalidValueError);
    EXPECT_THROW(Contract("", test::period_ending_in(10), 5),      errors::InvalidValueError);
}
