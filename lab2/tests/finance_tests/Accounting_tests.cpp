#include <gtest/gtest.h>

import lab2.finance.Accounting;
import lab2.finance.Payment;
import lab2.errors.Errors;
import lab2.common.Money;
import lab2.test_data;

using lab2::finance::PaymentMethod;
using lab2::finance::Accounting;
using lab2::common::Money;

namespace errors = lab2::errors;
namespace test   = lab2::test;

TEST(AccountingTest, PaymentBecomesIncome)
{
    Accounting accounting = test::make_accounting(1'000);
    accounting.issue_invoice("ЗК-1", Money(12'000), test::today());

    accounting.register_payment("ЗК-1", Money(12'000), PaymentMethod::bank_transfer, test::today());

    EXPECT_EQ(accounting.find_invoice("ЗК-1").vat(), Money(2'000));
    EXPECT_TRUE(accounting.find_invoice("ЗК-1").is_paid());
    EXPECT_EQ(accounting.income(),            Money(12'000));
    EXPECT_EQ(accounting.vat_due(),           Money(2'000));
    EXPECT_EQ(accounting.account().balance(), Money(112'000));
}

TEST(AccountingTest, RejectsSecondInvoiceAndUnknownOrder)
{
    Accounting accounting = test::make_accounting();
    accounting.issue_invoice("ЗК-1", Money(100), test::today());

    EXPECT_THROW(accounting.issue_invoice("ЗК-1", Money(100), test::today()), errors::DuplicateError);
    EXPECT_THROW(static_cast<void>(accounting.find_invoice("ЗК-2")),          errors::NotFoundError);
    EXPECT_THROW(accounting.register_payment("ЗК-2", Money(1), PaymentMethod::card, test::today()), errors::NotFoundError);
    EXPECT_EQ(accounting.invoices().size(), 1U);
}

TEST(AccountingTest, RejectedPaymentChangesNothing)
{
    Accounting accounting = test::make_accounting(1'000);
    accounting.issue_invoice("ЗК-1", Money(100), test::today());

    EXPECT_THROW(accounting.register_payment("ЗК-1", Money(101), PaymentMethod::card, test::today()), errors::PaymentError);
    EXPECT_EQ(accounting.income(), Money());
    EXPECT_EQ(accounting.account().balance(), Money::from_rubles(1'000));
}

TEST(AccountingTest, ExpensesAreLimitedByBalance)
{
    Accounting accounting = test::make_accounting(10);

    accounting.pay_expense(Money(400));

    EXPECT_EQ(accounting.expenses(), Money(400));
    EXPECT_NO_THROW(accounting.ensure_can_pay(Money(600)));
    EXPECT_THROW(accounting.ensure_can_pay(Money(601)), errors::PaymentError);
    EXPECT_THROW(accounting.pay_expense(Money(601)),    errors::PaymentError);
}

TEST(AccountingTest, RefundIsExpense)
{
    Accounting accounting = test::make_accounting(10);

    accounting.refund("ВЗ-1", Money(300), test::today());

    ASSERT_EQ(accounting.refunds().size(), 1U);
    EXPECT_TRUE(accounting.refunds().front().is_paid_out());
    EXPECT_EQ(accounting.expenses(), Money(300));
}

TEST(AccountingTest, VatIsPaidOnce)
{
    Accounting accounting = test::make_accounting();
    accounting.issue_invoice("ЗК-1", Money(12'000), test::today());
    accounting.register_payment("ЗК-1", Money(12'000), PaymentMethod::bank_transfer, test::today());

    EXPECT_EQ(accounting.pay_vat(), Money(2'000));
    EXPECT_EQ(accounting.pay_vat(), Money());
    EXPECT_EQ(accounting.vat_due(), Money());
}

//* Уплата НДС не меняет прибыль: он и до уплаты был чужими деньгами
TEST(AccountingTest, ProfitExcludesVatBeforeAndAfterPayment)
{
    Accounting accounting = test::make_accounting();
    accounting.issue_invoice("ЗК-1", Money(12'000), test::today());
    accounting.register_payment("ЗК-1", Money(12'000), PaymentMethod::bank_transfer, test::today());
    accounting.pay_expense(Money(4'000));

    EXPECT_EQ(accounting.profit(),     Money(6'000));
    EXPECT_EQ(accounting.profit_tax(), Money(600));

    static_cast<void>(accounting.pay_vat());
    EXPECT_EQ(accounting.profit(), Money(6'000));
}

TEST(AccountingTest, CountsReceivableAndOverdue)
{
    Accounting accounting = test::make_accounting();
    accounting.issue_invoice("ЗК-1", Money(100), test::today());
    accounting.issue_invoice("ЗК-2", Money(200), test::today().plus_days(30));

    EXPECT_EQ(accounting.receivable(), Money(300));
    EXPECT_EQ(accounting.overdue_count(test::today()), 0);
    EXPECT_EQ(accounting.overdue_count(test::today().plus_days(1)), 1);
}
