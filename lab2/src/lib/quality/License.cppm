module;

#include <string>

export module lab2.quality.License;

import lab2.common.DatePeriod;
import lab2.catalog.Drug;
import lab2.common.Date;

export namespace lab2::quality {
    class License
    {
        public:
            //* Создание и копирование

            License(std::string number, catalog::LicenseKind kind, common::DatePeriod validity);

            //* Доступ

            [[nodiscard]] const std::string&   number   () const noexcept { return number_; }
            [[nodiscard]] catalog::LicenseKind kind     () const noexcept { return kind_; }

            //* Методы

            [[nodiscard]] bool covers  (catalog::LicenseKind kind, common::Date today) const noexcept;
            void               suspend ();
            void               restore ();
            void               prolong (int days);

        private:
            //* Поля

            std::string          number_;
            catalog::LicenseKind kind_;
            common::DatePeriod   validity_;
            bool                 is_suspended_ = false;
    };
}
