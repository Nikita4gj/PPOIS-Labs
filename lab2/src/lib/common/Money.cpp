module;

#include <cstdint>
#include <cstdlib>
#include <compare>
#include <format>
#include <string>

module lab2.common.Money;

import lab2.errors.Errors;

namespace lab2::common {
    Money::Money(std::int64_t kopecks) : kopecks_(kopecks)
    {
        errors::require(kopecks >= -MAX_KOPECKS && kopecks <= MAX_KOPECKS, "Денежная сумма слишком большая");
    }

    Money Money::from_rubles(std::int64_t rubles, std::int64_t kopecks)
    {
        const std::int64_t max_rubles = MAX_KOPECKS / KOPECKS_IN_RUBLE;

        errors::require(rubles >= -max_rubles && rubles <= max_rubles, "Денежная сумма слишком большая");
        errors::require(kopecks >= 0 && kopecks < KOPECKS_IN_RUBLE, "Копеек должно быть от 0 до 99");

        return Money(rubles * KOPECKS_IN_RUBLE + kopecks);
    }

    //* Проверку границ делает конструктор Money, поэтому результат идёт через него
    Money& Money::operator+=(Money other)
    {
        *this = Money(kopecks_ + other.kopecks_);
        return *this;
    }

    Money& Money::operator-=(Money other)
    {
        *this = Money(kopecks_ - other.kopecks_);
        return *this;
    }

    Money Money::times(int count) const
    {
        return part(count, 1);
    }

    Money Money::part(int numerator, int denominator) const
    {
        errors::require(numerator >= 0 && denominator > 0, "Долю нужно задавать неотрицательной дробью");

        //* Проверка делением: само умножение могло бы переполнить int64_t
        const bool fits = numerator == 0 || std::abs(kopecks_) <= MAX_KOPECKS / numerator;
        errors::require(fits, "Денежная сумма слишком большая");

        const std::int64_t product  = kopecks_ * numerator;
        const std::int64_t half     = denominator / 2;
        const std::int64_t rounding = product >= 0 ? half : -half;

        return Money((product + rounding) / denominator);
    }

    Money Money::percent(int percent) const
    {
        return part(percent, FULL_PERCENT);
    }

    bool Money::is_positive() const noexcept
    {
        return kopecks_ > 0;
    }

    std::string Money::to_string() const
    {
        const std::string  sign     = kopecks_ < 0 ? "-" : "";
        const std::int64_t absolute = std::abs(kopecks_);

        return std::format("{}{}.{:02} руб.", sign, absolute / KOPECKS_IN_RUBLE, absolute % KOPECKS_IN_RUBLE);
    }

    Money operator+(Money first, Money second)
    {
        return first += second;
    }

    Money operator-(Money first, Money second)
    {
        return first -= second;
    }

    bool is_percent(int value) noexcept
    {
        return value >= 0 && value <= FULL_PERCENT;
    }

    //* Не = default в интерфейсе: gcc собирает такой оператор в каждом импортирующем файле и требует там <compare>
    std::strong_ordering Money::operator<=>(const Money& other) const noexcept
    {
        return kopecks_ <=> other.kopecks_;
    }
}
