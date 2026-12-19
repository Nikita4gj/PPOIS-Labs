module;

#include <compare>

module lab2.common.Quantity;

import lab2.errors.Errors;

namespace lab2::common {
    Quantity::Quantity(int packs) : packs_(packs)
    {
        errors::require(packs >= 0 && packs <= MAX_PACKS, "Количество упаковок должно быть от 0 до миллиона");
    }

    Quantity& Quantity::operator+=(Quantity other)
    {
        *this = Quantity(packs_ + other.packs_);
        return *this;
    }

    Quantity& Quantity::operator-=(Quantity other)
    {
        *this = Quantity(packs_ - other.packs_);
        return *this;
    }

    bool Quantity::is_zero() const noexcept
    {
        return packs_ == 0;
    }

    int Quantity::boxes_needed(int packs_per_box) const
    {
        errors::require(packs_per_box > 0, "В коробке должна быть хотя бы одна упаковка");

        const int full_boxes     = packs_ / packs_per_box;
        const int packs_left     = packs_ % packs_per_box;
        const int incomplete_box = packs_left > 0 ? 1 : 0;

        return full_boxes + incomplete_box;
    }

    Quantity operator+(Quantity first, Quantity second)
    {
        return first += second;
    }

    Quantity operator-(Quantity first, Quantity second)
    {
        return first -= second;
    }

    //* Не = default в интерфейсе: gcc собирает такой оператор в каждом импортирующем файле и требует там <compare>
    std::strong_ordering Quantity::operator<=>(const Quantity& other) const noexcept
    {
        return packs_ <=> other.packs_;
    }
}
