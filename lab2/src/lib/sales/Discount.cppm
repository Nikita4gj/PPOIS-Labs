module;

#include <string>

export module lab2.sales.Discount;

import lab2.common.Quantity;
import lab2.sales.OrderItem;
import lab2.common.Date;
import lab2.sales.Order;

export namespace lab2::sales {
    //* Правило скидки. Новое правило добавляется новым наследником, OrderDesk при этом не меняется
    class Discount
    {
        public:
            //* Создание и копирование

            explicit Discount(std::string name);

            Discount            (const Discount&) = delete;
            Discount& operator= (const Discount&) = delete;

            virtual ~Discount() = default;

            //* Доступ

            [[nodiscard]] const std::string& name() const noexcept { return name_; }

            //* Методы

            [[nodiscard]] virtual int percent_for(const Order& order, const OrderItem& item, common::Date today) const = 0;

        private:
            //* Поля

            std::string name_;
    };

    //* За большое количество одного препарата
    class VolumeDiscount final : public Discount
    {
        public:
            //* Создание и копирование

            VolumeDiscount(std::string name, common::Quantity threshold, int percent);

            //* Методы

            [[nodiscard]] int percent_for(const Order& order, const OrderItem& item, common::Date today) const override;

        private:
            //* Поля

            common::Quantity threshold_;
            int              percent_;
    };

    //* По договору с клиентом, но не больше предела компании
    class ContractDiscount final : public Discount
    {
        public:
            //* Создание и копирование

            ContractDiscount(std::string name, int max_percent);

            //* Методы

            [[nodiscard]] int percent_for(const Order& order, const OrderItem& item, common::Date today) const override;

        private:
            //* Поля

            int max_percent_;
    };
}
