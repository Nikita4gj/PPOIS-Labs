module;

#include <string>
#include <vector>

export module lab2.finance.Invoice;

import lab2.finance.Payment;
import lab2.common.Money;
import lab2.common.Date;

export namespace lab2::finance {
    //* Счёт за заказ. Инвариант: сумма оплат не больше суммы счёта
    class Invoice
    {
        public:
            //* Создание и копирование

            Invoice(std::string number, std::string order_number, common::Money amount, common::Money vat, common::Date due);

            //* Доступ

            [[nodiscard]] const std::string&          number       () const noexcept { return number_; }
            [[nodiscard]] const std::string&          order_number () const noexcept { return order_number_; }
            [[nodiscard]] common::Money               amount       () const noexcept { return amount_; }
            [[nodiscard]] common::Money               vat          () const noexcept { return vat_; }
            [[nodiscard]] common::Date                due          () const noexcept { return due_; }
            [[nodiscard]] const std::vector<Payment>& payments     () const noexcept { return payments_; }

            //* Методы

            void                        add_payment (Payment payment);
            [[nodiscard]] common::Money paid_total  () const;
            [[nodiscard]] common::Money debt        () const;
            [[nodiscard]] bool          is_paid     () const;
            [[nodiscard]] bool          is_overdue  (common::Date today) const;
            [[nodiscard]] common::Money penalty     (common::Date today) const;

        private:
            //* Поля

            std::string          number_;
            std::string          order_number_;
            common::Money        amount_;
            common::Money        vat_;
            common::Date         due_;
            std::vector<Payment> payments_;
    };
}
