#include <gtest/gtest.h>

import lab2.clients.CreditLimit;
import lab2.errors.Errors;
import lab2.common.Money;

using lab2::clients::CreditLimit;
using lab2::common::Money;

namespace errors = lab2::errors;

TEST(CreditLimitTest, TakeReducesAvailable)
{
    CreditLimit credit(Money(100));

    credit.take(Money(60));

    EXPECT_EQ(credit.limit(),     Money(100));
    EXPECT_EQ(credit.used(),      Money(60));
    EXPECT_EQ(credit.available(), Money(40));
}

TEST(CreditLimitTest, RejectsAmountAboveAvailableAndKeepsState)
{
    CreditLimit credit(Money(100));
    credit.take(Money(60));

    EXPECT_THROW(credit.take(Money(41)), errors::CreditLimitError);
    EXPECT_EQ(credit.used(), Money(60));
}

TEST(CreditLimitTest, RepayReturnsLimit)
{
    CreditLimit credit(Money(100));
    credit.take(Money(60));

    credit.repay(Money(50));

    EXPECT_EQ(credit.used(), Money(10));
    EXPECT_THROW(credit.repay(Money(11)), errors::InvalidValueError);
    EXPECT_THROW(credit.repay(Money()),   errors::InvalidValueError);
}

TEST(CreditLimitTest, IncreaseRaisesLimit)
{
    CreditLimit credit(Money(100));

    credit.increase(Money(50));

    EXPECT_EQ(credit.available(), Money(150));
    EXPECT_THROW(credit.increase(Money()), errors::InvalidValueError);
}

TEST(CreditLimitTest, RejectsNegativeLimitAndZeroCredit)
{
    CreditLimit credit(Money(100));

    EXPECT_THROW(CreditLimit(Money(-1)), errors::InvalidValueError);
    EXPECT_THROW(credit.take(Money()),   errors::InvalidValueError);
}
