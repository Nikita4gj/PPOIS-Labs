module;

#include <string_view>
#include <string>

export module lab2.catalog.Manufacturer;

import lab2.common.ContactInfo;
import lab2.common.Date;

export namespace lab2::catalog {
    class Manufacturer
    {
        public:
            //* Константы

            static constexpr std::string_view HOME_COUNTRY = "Беларусь";

            //* Создание и копирование

            Manufacturer(std::string name, std::string country, common::ContactInfo contacts, common::Date gmp_valid_until);

            //* Доступ

            [[nodiscard]] const std::string&         name     () const noexcept { return name_; }
            [[nodiscard]] const common::ContactInfo& contacts () const noexcept { return contacts_; }

            //* Методы

            [[nodiscard]] bool is_domestic   ()                  const noexcept;

            //* GMP: сертификат о том, что производство соответствует стандарту качества
            [[nodiscard]] bool has_valid_gmp (common::Date date) const noexcept;
            void               renew_gmp     (common::Date valid_until);

        private:
            //* Поля

            std::string         name_;
            std::string         country_;
            common::ContactInfo contacts_;
            common::Date        gmp_valid_until_;
    };
}
