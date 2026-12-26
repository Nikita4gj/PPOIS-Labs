module;

#include <algorithm>
#include <utility>
#include <format>
#include <string>

module lab2.finance.Invoice;

import lab2.finance.Payment;
import lab2.errors.Errors;
import lab2.common.Money;
import lab2.common.Date;

namespace lab2::finance {
    namespace {
        //* Пеня: процент за каждую полную неделю просрочки, но не больше предела
        constexpr int DAYS_IN_WEEK        = 7;
        constexpr int PENALTY_PER_WEEK    = 1;
        constexpr int MAX_PENALTY_PERCENT = 10;
    }

    Invoice::Invoice(std::string number, std::string order_number, common::Money amount, common::Money vat, common::Date due)
        : number_(std::move(number)),
          order_number_(std::move(order_number)),
          amount_(amount),
          vat_(vat),
          due_(due)
    {
        errors::require(!number_.empty() && !order_number_.empty(), "У счёта должны быть номер и номер заказа");
        errors::require(amount.is_positive() && vat < amount, "Сумма счёта должна быть больше нуля и больше НДС");
    }

    void Invoice::add_payment(Payment payment)
    {
        if(payment.amount() > debt())
            throw errors::PaymentError(std::format("По счёту {} осталось заплатить {}", number_, debt().to_string()));

        payments_.push_back(std::move(payment));
    }

    common::Money Invoice::paid_total() const
    {
        common::Money total;

        for(const Payment& payment : payments_)
            total += payment.amount();

        return total;
    }

    common::Money Invoice::debt() const
    {
        return amount_ - paid_total();
    }

    bool Invoice::is_paid() const
    {
        return !debt().is_positive();
    }

    bool Invoice::is_overdue(common::Date today) const
    {
        return !is_paid() && today > due_;
    }

    common::Money Invoice::penalty(common::Date today) const
    {
        if(!is_overdue(today))
            return common::Money();

        const int full_weeks = due_.days_until(today) / DAYS_IN_WEEK;
        const int percent    = std::min(full_weeks * PENALTY_PER_WEEK, MAX_PENALTY_PERCENT);

        return debt().percent(percent);
    }
}
