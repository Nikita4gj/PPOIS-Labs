module;

#include <utility>
#include <string>

module lab2.finance.Payment;

import lab2.errors.Errors;
import lab2.common.Money;
import lab2.common.Date;

namespace lab2::finance {
    namespace {
        constexpr int CARD_FEE_PERCENT = 2;

        //* Больше этой суммы между юридическими лицами платят только через банк
        constexpr int CASH_LIMIT_RUBLES = 1000;
    }

    Payment::Payment(std::string number, common::Money amount, PaymentMethod method, common::Date paid_on)
        : number_(std::move(number)),
          amount_(amount),
          method_(method),
          paid_on_(paid_on)
    {
        errors::require(!number_.empty(), "У платежа должен быть номер");

        if(!amount.is_positive())
            throw errors::PaymentError("Сумма платежа должна быть больше нуля");

        if(method == PaymentMethod::cash && amount > common::Money::from_rubles(CASH_LIMIT_RUBLES))
            throw errors::PaymentError("Сумма превышает предел расчётов наличными");
    }

    common::Money Payment::fee() const
    {
        return method_ == PaymentMethod::card ? amount_.percent(CARD_FEE_PERCENT) : common::Money();
    }

    common::Money Payment::net_amount() const
    {
        return amount_ - fee();
    }
}
