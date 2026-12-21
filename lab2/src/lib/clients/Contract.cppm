module;

#include <string>

export module lab2.clients.Contract;

import lab2.common.DatePeriod;
import lab2.common.Date;

export namespace lab2::clients {
    class Contract
    {
        public:
            //* Создание и копирование

            Contract(std::string number, common::DatePeriod period, int discount_percent);

            //* Доступ

            [[nodiscard]] const std::string& number           () const noexcept { return number_; }
            [[nodiscard]] int                discount_percent () const noexcept { return discount_percent_; }

            //* Методы

            [[nodiscard]] bool is_active        (common::Date today)           const noexcept;
            [[nodiscard]] bool is_expiring_soon (common::Date today, int days) const noexcept;
            void               terminate        ();
            void               prolong          (int days);

        private:
            //* Поля

            std::string        number_;
            common::DatePeriod period_;
            int                discount_percent_;
            bool               is_terminated_ = false;
    };
}
