module;

#include <utility>
#include <format>
#include <string>

module lab2.finance.BankAccount;

import lab2.errors.Errors;
import lab2.common.Money;

namespace lab2::finance {
    BankAccount::BankAccount(std::string number, common::Money initial_balance)
        : number_(std::move(number)),
          balance_(initial_balance)
    {
        errors::require(!number_.empty(), "У банковского счёта должен быть номер");
        errors::require(initial_balance >= common::Money(), "Начальный баланс не может быть отрицательным");
    }

    void BankAccount::deposit(common::Money amount)
    {
        errors::require(amount.is_positive(), "Сумма пополнения должна быть больше нуля");

        balance_ += amount;
        operations_.push_back(amount);
    }

    bool BankAccount::can_withdraw(common::Money amount) const noexcept
    {
        return amount <= balance_;
    }

    void BankAccount::withdraw(common::Money amount)
    {
        errors::require(amount.is_positive(), "Сумма списания должна быть больше нуля");

        if(!can_withdraw(amount))
            throw errors::PaymentError(std::format("На счёте {} недостаточно денег: нужно {}, есть {}",
                                                   number_, amount.to_string(), balance_.to_string()));

        balance_ -= amount;
        operations_.push_back(amount);
    }

    //* Списание стоит первым: если денег не хватает, получатель ничего не получит
    void BankAccount::transfer_to(BankAccount& recipient, common::Money amount)
    {
        withdraw(amount);
        recipient.deposit(amount);
    }

    common::Money BankAccount::turnover() const
    {
        common::Money total;

        for(const common::Money amount : operations_)
            total += amount;

        return total;
    }
}
