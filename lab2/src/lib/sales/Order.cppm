module;

#include <optional>
#include <cstdint>
#include <string>
#include <vector>

export module lab2.sales.Order;

import lab2.common.Quantity;
import lab2.sales.OrderItem;
import lab2.clients.Client;
import lab2.catalog.Drug;
import lab2.common.Money;
import lab2.common.Date;

export namespace lab2::sales {
    enum class OrderStatus : std::uint8_t
    { draft, confirmed, shipped, delivered, closed, cancelled };

    [[nodiscard]] std::string to_string(OrderStatus status);

    //* Заказ с конечным автоматом статусов: черновик, подтверждён, отгружен, доставлен, закрыт.
    //* Отменить можно только до отгрузки, менять состав можно только в черновике
    class Order
    {
        private:
            //* Методы

            void                     change_status (OrderStatus next);
            void                     ensure_draft  () const;
            [[nodiscard]] OrderItem* find_item     (const std::string& sku) noexcept;

        public:
            //* Создание и копирование

            Order(std::string number, clients::Client& client, common::Date created);

            //* Доступ

            [[nodiscard]] const std::string&            number  () const noexcept { return number_; }
            [[nodiscard]] clients::Client&              client  () const noexcept { return *client_; }
            [[nodiscard]] common::Date                  created () const noexcept { return created_; }
            [[nodiscard]] OrderStatus                   status  () const noexcept { return status_; }
            [[nodiscard]] const std::vector<OrderItem>& items   () const noexcept { return items_; }

            //* Методы

            void                                            add_item             (const catalog::Drug& drug, common::Quantity quantity,
                                                                                  common::Money unit_price);
            void                                            remove_item          (const std::string& sku);
            void                                            apply_discount       (const std::string& sku, int percent);
            [[nodiscard]] const OrderItem&                  item                 (const std::string& sku) const;

            [[nodiscard]] common::Quantity                  quantity_of          (const std::string& sku) const noexcept;
            [[nodiscard]] common::Quantity                  total_packs          () const;
            [[nodiscard]] common::Money                     total                () const;
            [[nodiscard]] std::vector<const catalog::Drug*> drugs                () const;

            void                                            ensure_status        (OrderStatus expected) const;
            void                                            confirm              ();
            void                                            mark_shipped         ();
            void                                            mark_delivered       (common::Date today);
            void                                            close                ();
            void                                            cancel               ();

            [[nodiscard]] int                               days_since_delivery  (common::Date today) const;
            void                                            register_return      (const std::string& sku, common::Quantity quantity);

        private:
            //* Поля

            std::string                 number_;

            //* Клиентом владеет ClientRegistry, он не удаляет клиентов и живёт дольше заказов.
            //* Указатель не на const: подтверждение и оплата заказа меняют кредит клиента
            clients::Client*            client_;
            common::Date                created_;
            OrderStatus                 status_ = OrderStatus::draft;
            std::vector<OrderItem>      items_;
            std::optional<common::Date> delivered_on_;
    };
}
