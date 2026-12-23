module;

#include <cstdint>
#include <string>

export module lab2.sales.ProductReturn;

import lab2.common.Quantity;
import lab2.common.Money;
import lab2.common.Date;
import lab2.sales.Order;

export namespace lab2::sales {
    enum class ReturnReason : std::uint8_t
    { defect, wrong_item, excess };

    //* Заявка на возврат. Возвращённое не продаётся снова: неизвестно, как его хранил клиент
    class ProductReturn
    {
        public:
            //* Константы

            static constexpr int RETURN_WINDOW_DAYS = 14;

            //* Создание и копирование

            ProductReturn(std::string number, std::string order_number, std::string sku, common::Quantity quantity,
                          ReturnReason reason, common::Date requested);

            //* Доступ

            [[nodiscard]] const std::string& number       () const noexcept { return number_; }
            [[nodiscard]] const std::string& order_number () const noexcept { return order_number_; }

            //* Методы

            void                        ensure_allowed (const Order& order) const;
            [[nodiscard]] common::Money refund_amount  (const Order& order) const;
            void                        apply_to       (Order& order) const;

        private:
            //* Поля

            std::string      number_;
            std::string      order_number_;
            std::string      sku_;
            common::Quantity quantity_;
            ReturnReason     reason_;
            common::Date     requested_;
    };
}
