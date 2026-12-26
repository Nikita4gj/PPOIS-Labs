module;

#include <utility>
#include <string>

module lab2.catalog.Manufacturer;

import lab2.common.ContactInfo;
import lab2.errors.Errors;
import lab2.common.Date;

namespace lab2::catalog {
    Manufacturer::Manufacturer(std::string name, std::string country, common::ContactInfo contacts, common::Date gmp_valid_until)
        : name_(std::move(name)),
          country_(std::move(country)),
          contacts_(std::move(contacts)),
          gmp_valid_until_(gmp_valid_until)
    {
        errors::require(!name_.empty() && !country_.empty(), "У производителя должны быть название и страна");
    }

    bool Manufacturer::is_domestic() const noexcept
    {
        return country_ == HOME_COUNTRY;
    }

    bool Manufacturer::has_valid_gmp(common::Date date) const noexcept
    {
        return date <= gmp_valid_until_;
    }

    void Manufacturer::renew_gmp(common::Date valid_until)
    {
        errors::require(valid_until > gmp_valid_until_, "Новый сертификат GMP должен действовать дольше прежнего");

        gmp_valid_until_ = valid_until;
    }
}
