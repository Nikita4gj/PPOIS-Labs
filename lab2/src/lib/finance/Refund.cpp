module;

#include <utility>
#include <format>
#include <string>

module lab2.finance.Refund;

import lab2.finance.BankAccount;
import lab2.errors.Errors;
import lab2.common.Money;
import lab2.common.Date;

namespace lab2::finance {
    Refund::Refund(std::string return_number, common::Money amount, common::Date created)
        : return_number_(std::move(return_number)),
          amount_(amount),
          created_(created)
    {
        errors::require(!return_number_.empty(), "Возврат денег делают по номеру заявки");
        errors::require(amount.is_positive(), "Сумма возврата должна быть больше нуля");
    }

    void Refund::pay_out_from(BankAccount& account)
    {
        if(is_paid_out_)
            throw errors::InvalidStateError(std::format("Деньги по заявке {} уже выплачены", return_number_));

        account.withdraw(amount_);
        is_paid_out_ = true;
    }
}
