module;

#include <utility>
#include <format>
#include <string>

module lab2.sales.ProductReturn;

import lab2.common.Quantity;
import lab2.sales.OrderItem;
import lab2.errors.Errors;
import lab2.common.Money;
import lab2.common.Date;
import lab2.sales.Order;

namespace lab2::sales {
    ProductReturn::ProductReturn(std::string number, std::string order_number, std::string sku, common::Quantity quantity,
                                 ReturnReason reason, common::Date requested)
        : number_(std::move(number)),
          order_number_(std::move(order_number)),
          sku_(std::move(sku)),
          quantity_(quantity),
          reason_(reason),
          requested_(requested)
    {
        errors::require(!number_.empty() && !order_number_.empty() && !sku_.empty(), "В заявке нужны номер, заказ и препарат");
        errors::require(!quantity.is_zero(), "Нельзя вернуть ноль упаковок");
    }

    void ProductReturn::ensure_allowed(const Order& order) const
    {
        //* Закрытый заказ доставлен и оплачен, иначе возвращать пока нечего
        order.ensure_status(OrderStatus::closed);

        const OrderItem& item = order.item(sku_);

        if(!item.drug().is_returnable())
            throw errors::ReturnError(std::format("Препарат {} возврату не подлежит", item.drug().name()));

        if(quantity_ > item.returnable())
            throw errors::ReturnError(std::format("Вернуть можно не больше {} уп.", item.returnable().packs()));

        //* Брак принимают и после окончания срока возврата
        if(reason_ != ReturnReason::defect && order.days_since_delivery(requested_) > RETURN_WINDOW_DAYS)
            throw errors::ReturnError(std::format("С доставки прошло больше {} дней", RETURN_WINDOW_DAYS));
    }

    common::Money ProductReturn::refund_amount(const Order& order) const
    {
        const OrderItem& item = order.item(sku_);

        return item.cost_of(quantity_);
    }

    void ProductReturn::apply_to(Order& order) const
    {
        ensure_allowed(order);

        order.register_return(sku_, quantity_);
    }
}
