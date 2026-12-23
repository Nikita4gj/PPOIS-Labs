#include <gtest/gtest.h>

import lab2.finance.Invoice;
import lab2.finance.Payment;
import lab2.errors.Errors;
import lab2.common.Money;
import lab2.test_data;

using lab2::finance::PaymentMethod;
using lab2::finance::Invoice;
using lab2::finance::Payment;
using lab2::common::Money;

namespace errors = lab2::errors;
namespace test   = lab2::test;

namespace {
    //* Счёт на 100 рублей, оплатить до сегодняшнего дня
    Invoice make_invoice()
    {
        return Invoice("СЧ-1", "ЗК-1", Money(10'000), Money(1'000), test::today());
    }

    Payment transfer(Money amount)
    {
        return Payment("ПЛ-1", amount, PaymentMethod::bank_transfer, test::today());
    }
}

TEST(InvoiceTest, PartialPaymentsReduceDebt)
{
    Invoice invoice = make_invoice();

    invoice.add_payment(transfer(Money(4'000)));
    EXPECT_EQ(invoice.debt(), Money(6'000));
    EXPECT_FALSE(invoice.is_paid());

    invoice.add_payment(transfer(Money(6'000)));
    EXPECT_TRUE(invoice.is_paid());
    EXPECT_EQ(invoice.paid_total(), Money(10'000));
    EXPECT_EQ(invoice.payments().size(), 2U);
}

TEST(InvoiceTest, RejectsOverpayment)
{
    Invoice invoice = make_invoice();

    EXPECT_THROW(invoice.add_payment(transfer(Money(10'001))), errors::PaymentError);
    EXPECT_EQ(invoice.debt(), Money(10'000));
}

TEST(InvoiceTest, OverdueStartsAfterDueDate)
{
    Invoice invoice = make_invoice();

    EXPECT_FALSE(invoice.is_overdue(test::today()));
    EXPECT_TRUE(invoice.is_overdue(test::today().plus_days(1)));

    invoice.add_payment(transfer(Money(10'000)));
    EXPECT_FALSE(invoice.is_overdue(test::today().plus_days(1)));
}

TEST(InvoiceTest, PenaltyGrowsByWeekUpToLimit)
{
    const Invoice invoice = make_invoice();

    EXPECT_EQ(invoice.penalty(test::today()),                Money());
    EXPECT_EQ(invoice.penalty(test::today().plus_days(6)),   Money());
    EXPECT_EQ(invoice.penalty(test::today().plus_days(14)),  Money(200));
    EXPECT_EQ(invoice.penalty(test::today().plus_days(700)), Money(1'000));
}

TEST(InvoiceTest, RejectsWrongData)
{
    EXPECT_THROW(Invoice("", "ЗК-1", Money(100), Money(10), test::today()),     errors::InvalidValueError);
    EXPECT_THROW(Invoice("СЧ-1", "ЗК-1", Money(), Money(), test::today()),      errors::InvalidValueError);
    EXPECT_THROW(Invoice("СЧ-1", "ЗК-1", Money(10), Money(10), test::today()),  errors::InvalidValueError);
}
