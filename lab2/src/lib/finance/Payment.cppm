module;

#include <cstdint>
#include <string>

export module lab2.finance.Payment;

import lab2.common.Money;
import lab2.common.Date;

export namespace lab2::finance {
    enum class PaymentMethod : std::uint8_t
    { bank_transfer, card, cash };

    class Payment
    {
        public:
            //* Создание и копирование

            Payment(std::string number, common::Money amount, PaymentMethod method, common::Date paid_on);

            //* Доступ

            [[nodiscard]] const std::string& number  () const noexcept { return number_; }
            [[nodiscard]] common::Money      amount  () const noexcept { return amount_; }
            [[nodiscard]] common::Date       paid_on () const noexcept { return paid_on_; }

            //* Методы

            //* Комиссия банка: её платит компания, а не клиент
            [[nodiscard]] common::Money fee        () const;
            [[nodiscard]] common::Money net_amount () const;

        private:
            //* Поля

            std::string   number_;
            common::Money amount_;
            PaymentMethod method_;
            common::Date  paid_on_;
    };
}
