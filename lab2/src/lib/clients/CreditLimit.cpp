module;

#include <format>

module lab2.clients.CreditLimit;

import lab2.errors.Errors;
import lab2.common.Money;

namespace lab2::clients {
    CreditLimit::CreditLimit(common::Money limit) : limit_(limit)
    {
        errors::require(limit >= common::Money(), "Кредитный лимит не может быть отрицательным");
    }

    common::Money CreditLimit::available() const
    {
        return limit_ - used_;
    }

    void CreditLimit::take(common::Money amount)
    {
        errors::require(amount.is_positive(), "Сумма должна быть больше нуля");

        if(amount > available())
            throw errors::CreditLimitError(std::format("Не хватает кредитного лимита: нужно {}, доступно {}",
                                                       amount.to_string(), available().to_string()));

        used_ += amount;
    }

    void CreditLimit::repay(common::Money amount)
    {
        errors::require(amount.is_positive(), "Сумма должна быть больше нуля");
        errors::require(amount <= used_, "Нельзя погасить больше, чем занято");

        used_ -= amount;
    }

    void CreditLimit::increase(common::Money amount)
    {
        errors::require(amount.is_positive(), "Лимит увеличивают на положительную сумму");

        limit_ += amount;
    }
}
