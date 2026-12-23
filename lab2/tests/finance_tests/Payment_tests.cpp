#include <gtest/gtest.h>

import lab2.finance.Payment;
import lab2.errors.Errors;
import lab2.common.Money;
import lab2.test_data;

using lab2::finance::PaymentMethod;
using lab2::finance::Payment;
using lab2::common::Money;

namespace errors = lab2::errors;
namespace test   = lab2::test;

TEST(PaymentTest, OnlyCardHasFee)
{
    const Payment card    ("ПЛ-1", Money(10'000), PaymentMethod::card,          test::today());
    const Payment transfer("ПЛ-2", Money(10'000), PaymentMethod::bank_transfer, test::today());

    EXPECT_EQ(card.fee(),            Money(200));
    EXPECT_EQ(card.net_amount(),     Money(9'800));
    EXPECT_EQ(transfer.fee(),        Money());
    EXPECT_EQ(transfer.net_amount(), Money(10'000));
    EXPECT_EQ(card.number(),         "ПЛ-1");
    EXPECT_EQ(card.paid_on(),        test::today());
}

TEST(PaymentTest, CashIsLimited)
{
    EXPECT_NO_THROW(Payment("ПЛ-1", Money::from_rubles(1000), PaymentMethod::cash, test::today()));
    EXPECT_THROW(Payment("ПЛ-1", Money::from_rubles(1000, 1), PaymentMethod::cash, test::today()), errors::PaymentError);
}

TEST(PaymentTest, RejectsZeroAmountAndEmptyNumber)
{
    EXPECT_THROW(Payment("ПЛ-1", Money(), PaymentMethod::card, test::today()), errors::PaymentError);
    EXPECT_THROW(Payment("", Money(1), PaymentMethod::card, test::today()),    errors::InvalidValueError);
}
