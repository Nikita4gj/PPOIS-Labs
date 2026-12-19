module lab2.common.DatePeriod;

import lab2.errors.Errors;
import lab2.common.Date;

namespace lab2::common {
    DatePeriod::DatePeriod(Date from, Date to) : from_(from), to_(to)
    {
        errors::require(from <= to, "Начало периода не может быть позже конца");
    }

    bool DatePeriod::contains(Date date) const noexcept
    {
        return from_ <= date && date <= to_;
    }

    int DatePeriod::days_left(Date today) const noexcept
    {
        return today.days_until(to_);
    }

    void DatePeriod::prolong(int days)
    {
        errors::require(days > 0, "Продлить период можно только на положительное число дней");

        to_ = to_.plus_days(days);
    }
}
