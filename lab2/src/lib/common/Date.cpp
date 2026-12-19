module;

#include <compare>
#include <chrono>
#include <format>
#include <string>

module lab2.common.Date;

import lab2.errors.Errors;

namespace lab2::common {
    Date::Date(int year, unsigned month, unsigned day) : day_number_(0)
    {
        const std::chrono::year_month_day calendar_date{std::chrono::year(year), std::chrono::month(month), std::chrono::day(day)};

        errors::require(calendar_date.ok(), "Такой даты нет в календаре");

        const std::chrono::sys_days days_from_epoch(calendar_date);
        day_number_ = static_cast<int>(days_from_epoch.time_since_epoch().count());
    }

    Date Date::plus_days(int days) const noexcept
    {
        return Date(day_number_ + days);
    }

    int Date::days_until(Date other) const noexcept
    {
        return other.day_number_ - day_number_;
    }

    std::string Date::to_string() const
    {
        const std::chrono::sys_days       days_from_epoch{std::chrono::days(day_number_)};
        const std::chrono::year_month_day calendar_date(days_from_epoch);

        const int      year  = static_cast<int>(calendar_date.year());
        const unsigned month = static_cast<unsigned>(calendar_date.month());
        const unsigned day   = static_cast<unsigned>(calendar_date.day());

        return std::format("{:02}.{:02}.{}", day, month, year);
    }

    //* Не = default в интерфейсе: gcc собирает такой оператор в каждом импортирующем файле и требует там <compare>
    std::strong_ordering Date::operator<=>(const Date& other) const noexcept
    {
        return day_number_ <=> other.day_number_;
    }
}
