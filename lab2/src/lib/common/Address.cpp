module;

#include <utility>
#include <format>
#include <string>

module lab2.common.Address;

import lab2.errors.Errors;

namespace lab2::common {
    Address::Address(std::string city, std::string street, std::string building, std::string postal_code)
        : city_(std::move(city)),
          street_(std::move(street)),
          building_(std::move(building)),
          postal_code_(std::move(postal_code))
    {
        errors::require(!city_.empty() && !street_.empty() && !building_.empty(), "В адресе нужны город, улица и дом");
        errors::require(!postal_code_.empty(), "В адресе нужен почтовый индекс");
    }

    bool Address::is_same_city(const Address& other) const noexcept
    {
        return city_ == other.city_;
    }

    std::string Address::to_string() const
    {
        return std::format("{}, г. {}, ул. {}, д. {}", postal_code_, city_, street_, building_);
    }
}
