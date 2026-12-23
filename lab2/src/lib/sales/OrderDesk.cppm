module;

#include <memory>
#include <string>
#include <vector>

export module lab2.sales.OrderDesk;

import lab2.common.DocumentNumerator;
import lab2.warehouse.Warehouse;
import lab2.common.Quantity;
import lab2.sales.OrderItem;
import lab2.sales.PriceList;
import lab2.clients.Client;
import lab2.sales.Discount;
import lab2.catalog.Drug;
import lab2.common.Money;
import lab2.common.Date;
import lab2.sales.Order;

export namespace lab2::sales {
    //* Оформление заказов: проверяет клиента и препарат, считает скидки, берёт кредит и ставит резерв
    class OrderDesk
    {
        private:
            //* Методы

            [[nodiscard]] int best_discount        (const Order& order, const OrderItem& item, common::Date today) const;
            void              apply_best_discounts (Order& order, common::Date today) const;
            void              check_before_confirm (const Order& order, const warehouse::Warehouse& warehouse, common::Date today) const;

        public:
            //* Создание и копирование

            explicit OrderDesk(PriceList prices);

            //* Доступ

            [[nodiscard]] const PriceList&                           prices () const noexcept { return prices_; }
            [[nodiscard]] const std::vector<std::unique_ptr<Order>>& orders () const noexcept { return orders_; }

            //* Методы

            void                 add_discount      (std::unique_ptr<Discount> discount);
            void                 set_price         (const catalog::Drug& drug, common::Money purchase_price, int markup_percent);

            Order&               create_order      (clients::Client& client, common::Date today);
            [[nodiscard]] Order& find_order        (const std::string& number) const;

            //* const: меняются заказ, клиент и склад из параметров, а не сам отдел
            void                 add_item          (Order& order, const catalog::Drug& drug, common::Quantity quantity, common::Date today) const;
            void                 confirm           (Order& order, warehouse::Warehouse& warehouse, common::Date today) const;
            void                 cancel            (Order& order, warehouse::Warehouse& warehouse) const;

            [[nodiscard]] int    count_with_status (OrderStatus status) const noexcept;

            //* Подтверждённые, но ещё не закрытые
            [[nodiscard]] int    count_in_work     () const noexcept;

        private:
            //* Поля

            PriceList                              prices_;
            std::vector<std::unique_ptr<Discount>> discounts_;

            //* unique_ptr, а не значения: ссылки на заказы остаются верными, когда вектор растёт
            std::vector<std::unique_ptr<Order>>    orders_;
            common::DocumentNumerator              order_numbers_;
    };
}
