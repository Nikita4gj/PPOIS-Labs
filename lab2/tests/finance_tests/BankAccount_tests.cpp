#include <gtest/gtest.h>

import lab2.finance.BankAccount;
import lab2.finance.Refund;
import lab2.errors.Errors;
import lab2.common.Money;
import lab2.test_data;

using lab2::finance::BankAccount;
using lab2::finance::Refund;
using lab2::common::Money;

namespace errors = lab2::errors;
namespace test   = lab2::test;

TEST(BankAccountTest, DepositAndWithdrawChangeBalance)
{
    BankAccount account("BY-1", Money(100));

    account.deposit(Money(50));
    account.withdraw(Money(30));

    EXPECT_EQ(account.number(),   "BY-1");
    EXPECT_EQ(account.balance(),  Money(120));
    EXPECT_EQ(account.turnover(), Money(80));
}

TEST(BankAccountTest, RejectsWithdrawAboveBalance)
{
    BankAccount account("BY-1", Money(100));

    EXPECT_FALSE(account.can_withdraw(Money(101)));
    EXPECT_THROW(account.withdraw(Money(101)), errors::PaymentError);
    EXPECT_EQ(account.balance(), Money(100));
}

TEST(BankAccountTest, TransferMovesMoneyOrChangesNothing)
{
    BankAccount sender   ("BY-1", Money(100));
    BankAccount recipient("BY-2", Money());

    sender.transfer_to(recipient, Money(70));
    EXPECT_EQ(sender.balance(),    Money(30));
    EXPECT_EQ(recipient.balance(), Money(70));

    EXPECT_THROW(sender.transfer_to(recipient, Money(31)), errors::PaymentError);
    EXPECT_EQ(recipient.balance(), Money(70));
}

TEST(BankAccountTest, RejectsWrongAmounts)
{
    BankAccount account("BY-1", Money(100));

    EXPECT_THROW(account.deposit(Money()),      errors::InvalidValueError);
    EXPECT_THROW(account.withdraw(Money(-1)),   errors::InvalidValueError);
    EXPECT_THROW(BankAccount("", Money()),      errors::InvalidValueError);
    EXPECT_THROW(BankAccount("BY", Money(-1)),  errors::InvalidValueError);
}

TEST(RefundTest, IsPaidOutOnlyOnce)
{
    BankAccount account("BY-1", Money(100));
    Refund      refund("ВЗ-1", Money(40), test::today());

    refund.pay_out_from(account);

    EXPECT_TRUE(refund.is_paid_out());
    EXPECT_EQ(refund.return_number(), "ВЗ-1");
    EXPECT_EQ(refund.amount(),        Money(40));
    EXPECT_EQ(refund.created(),       test::today());
    EXPECT_EQ(account.balance(),      Money(60));
    EXPECT_THROW(refund.pay_out_from(account), errors::InvalidStateError);
}

TEST(RefundTest, StaysUnpaidWhenMoneyIsShort)
{
    BankAccount account("BY-1", Money(10));
    Refund      refund("ВЗ-1", Money(40), test::today());

    EXPECT_THROW(refund.pay_out_from(account), errors::PaymentError);
    EXPECT_FALSE(refund.is_paid_out());
    EXPECT_THROW(Refund("", Money(1), test::today()),    errors::InvalidValueError);
    EXPECT_THROW(Refund("ВЗ-1", Money(), test::today()), errors::InvalidValueError);
}
