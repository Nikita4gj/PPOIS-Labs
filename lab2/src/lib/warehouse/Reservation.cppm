module;

#include <string>

export module lab2.warehouse.Reservation;

import lab2.common.Quantity;

export namespace lab2::warehouse {
    //* Часть партии, отложенная под заказ
    class Reservation
    {
        public:
            //* Создание и копирование

            Reservation(std::string order_number, std::string batch_number, common::Quantity quantity);

            //* Доступ

            [[nodiscard]] const std::string& order_number () const noexcept { return order_number_; }
            [[nodiscard]] const std::string& batch_number () const noexcept { return batch_number_; }
            [[nodiscard]] common::Quantity   quantity     () const noexcept { return quantity_; }

            //* Методы

            [[nodiscard]] bool belongs_to    (const std::string& order_number) const noexcept;
            [[nodiscard]] bool is_from_batch (const std::string& batch_number) const noexcept;

        private:
            //* Поля

            std::string      order_number_;
            std::string      batch_number_;
            common::Quantity quantity_;
    };
}
