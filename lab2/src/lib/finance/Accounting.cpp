module;

#include <utility>
#include <format>
#include <string>

module lab2.finance.Accounting;

import lab2.finance.TaxCalculator;
import lab2.finance.BankAccount;
import lab2.finance.Invoice;
import lab2.finance.Payment;
import lab2.finance.Refund;
import lab2.errors.Errors;
import lab2.common.Money;
import lab2.common.Date;

namespace lab2::finance {
    Accounting::Accounting(BankAccount account, BankAccount budget_account, TaxCalculator taxes)
        : account_(std::move(account)),
          budget_account_(std::move(budget_account)),
          taxes_(taxes),
          invoice_numbers_("СЧ"),
          payment_numbers_("ПЛ")
    {}

    void Accounting::issue_invoice(const std::string& order_number, common::Money amount, common::Date due)
    {
        for(const Invoice& invoice : invoices_)
        {
            if(invoice.order_number() == order_number)
                throw errors::DuplicateError(std::format("Счёт за заказ {} уже выставлен", order_number));
        }

        const common::Money vat = taxes_.vat_included_in(amount);
        invoices_.emplace_back(invoice_numbers_.next(), order_number, amount, vat, due);
    }

    const Invoice& Accounting::find_invoice(const std::string& order_number) const
    {
        for(const Invoice& invoice : invoices_)
        {
            if(invoice.order_number() == order_number)
                return invoice;
        }

        throw errors::NotFoundError(std::format("Счёта за заказ {} нет", order_number));
    }

    Invoice& Accounting::invoice_for(const std::string& order_number)
    {
        for(Invoice& invoice : invoices_)
        {
            if(invoice.order_number() == order_number)
                return invoice;
        }

        throw errors::NotFoundError(std::format("Счёта за заказ {} нет", order_number));
    }

    void Accounting::register_payment(const std::string& order_number, common::Money amount, PaymentMethod method, common::Date today)
    {
        Invoice&      invoice = invoice_for(order_number);
        const Payment payment(payment_numbers_.next(), amount, method, today);

        invoice.add_payment(payment);
        account_.deposit(payment.net_amount());

        income_   += payment.net_amount();
        vat_due_  += taxes_.vat_included_in(amount);
    }

    void Accounting::ensure_can_pay(common::Money amount) const
    {
        if(!account_.can_withdraw(amount))
            throw errors::PaymentError(std::format("Компании не хватает денег: нужно {}, есть {}",
                                                   amount.to_string(), account_.balance().to_string()));
    }

    void Accounting::pay_expense(common::Money amount)
    {
        account_.withdraw(amount);
        expenses_ += amount;
    }

    void Accounting::refund(const std::string& return_number, common::Money amount, common::Date today)
    {
        Refund refund(return_number, amount, today);

        refund.pay_out_from(account_);
        expenses_ += amount;
        refunds_.push_back(std::move(refund));
    }

    common::Money Accounting::pay_vat()
    {
        const common::Money paid = vat_due_;

        if(!paid.is_positive())
            return paid;

        account_.transfer_to(budget_account_, paid);
        expenses_ += paid;
        vat_due_   = common::Money();

        return paid;
    }

    common::Money Accounting::receivable() const
    {
        common::Money total;

        for(const Invoice& invoice : invoices_)
            total += invoice.debt();

        return total;
    }

    int Accounting::overdue_count(common::Date today) const
    {
        int count = 0;

        for(const Invoice& invoice : invoices_)
        {
            if(invoice.is_overdue(today))
                ++count;
        }

        return count;
    }

    common::Money Accounting::profit() const
    {
        return income_ - expenses_ - vat_due_;
    }

    common::Money Accounting::profit_tax() const
    {
        return taxes_.profit_tax(profit());
    }
}
