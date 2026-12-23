module;

#include <string>

export module lab2.finance.Refund;

import lab2.finance.BankAccount;
import lab2.common.Money;
import lab2.common.Date;

export namespace lab2::finance {
    //* Возврат денег клиенту по одобренной заявке
    class Refund
    {
        public:
            //* Создание и копирование

            Refund(std::string return_number, common::Money amount, common::Date created);

            //* Доступ

            [[nodiscard]] const std::string& return_number () const noexcept { return return_number_; }
            [[nodiscard]] common::Money      amount        () const noexcept { return amount_; }
            [[nodiscard]] common::Date       created       () const noexcept { return created_; }
            [[nodiscard]] bool               is_paid_out   () const noexcept { return is_paid_out_; }

            //* Методы

            void pay_out_from(BankAccount& account);

        private:
            //* Поля

            std::string   return_number_;
            common::Money amount_;
            common::Date  created_;
            bool          is_paid_out_ = false;
    };
}
