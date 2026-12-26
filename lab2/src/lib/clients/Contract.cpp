module;

#include <utility>
#include <format>
#include <string>

module lab2.clients.Contract;

import lab2.common.DatePeriod;
import lab2.errors.Errors;
import lab2.common.Money;
import lab2.common.Date;

namespace lab2::clients {
    Contract::Contract(std::string number, common::DatePeriod period, int discount_percent)
        : number_(std::move(number)),
          period_(period),
          discount_percent_(discount_percent)
    {
        errors::require(!number_.empty(), "У договора должен быть номер");
        errors::require(common::is_percent(discount_percent), "Скидка по договору должна быть от 0 до 100 процентов");
    }

    bool Contract::is_active(common::Date today) const noexcept
    {
        return !is_terminated_ && period_.contains(today);
    }

    bool Contract::is_expiring_soon(common::Date today, int days) const noexcept
    {
        return is_active(today) && period_.days_left(today) <= days;
    }

    void Contract::terminate()
    {
        if(is_terminated_)
            throw errors::InvalidStateError(std::format("Договор {} уже расторгнут", number_));

        is_terminated_ = true;
    }

    void Contract::prolong(int days)
    {
        if(is_terminated_)
            throw errors::InvalidStateError(std::format("Договор {} расторгнут, продлить его нельзя", number_));

        period_.prolong(days);
    }
}
