module;

#include <utility>
#include <string>

module lab2.warehouse.Reservation;

import lab2.common.Quantity;
import lab2.errors.Errors;

namespace lab2::warehouse {
    Reservation::Reservation(std::string order_number, std::string batch_number, common::Quantity quantity)
        : order_number_(std::move(order_number)),
          batch_number_(std::move(batch_number)),
          quantity_(quantity)
    {
        errors::require(!quantity.is_zero(), "Нельзя зарезервировать ноль упаковок");
    }

    bool Reservation::belongs_to(const std::string& order_number) const noexcept
    {
        return order_number_ == order_number;
    }

    bool Reservation::is_from_batch(const std::string& batch_number) const noexcept
    {
        return batch_number_ == batch_number;
    }
}
