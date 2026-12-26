module;

#include <algorithm>
#include <utility>
#include <format>
#include <memory>
#include <string>

module lab2.sales.OrderDesk;

import lab2.warehouse.Warehouse;
import lab2.common.Quantity;
import lab2.sales.OrderItem;
import lab2.sales.PriceList;
import lab2.clients.Client;
import lab2.sales.Discount;
import lab2.errors.Errors;
import lab2.catalog.Drug;
import lab2.common.Money;
import lab2.common.Date;
import lab2.sales.Order;

namespace lab2::sales {
    OrderDesk::OrderDesk(PriceList prices)
        : prices_(std::move(prices)),
          order_numbers_("ЗК")
    {}

    void OrderDesk::add_discount(std::unique_ptr<Discount> discount)
    {
        errors::require(discount != nullptr, "Нельзя добавить пустую скидку");

        discounts_.push_back(std::move(discount));
    }

    void OrderDesk::set_price(const catalog::Drug& drug, common::Money purchase_price, int markup_percent)
    {
        prices_.set_price(drug, purchase_price, markup_percent);
    }

    Order& OrderDesk::create_order(clients::Client& client, common::Date today)
    {
        orders_.push_back(std::make_unique<Order>(order_numbers_.next(), client, today));

        return *orders_.back();
    }

    Order& OrderDesk::find_order(const std::string& number) const
    {
        for(const auto& order : orders_)
        {
            if(order->number() == number)
                return *order;
        }

        throw errors::NotFoundError(std::format("Заказа {} нет", number));
    }

    void OrderDesk::add_item(Order& order, const catalog::Drug& drug, common::Quantity quantity, common::Date today) const
    {
        order.client().ensure_may_buy(drug, today);

        const auto             order_limit = drug.order_limit();
        const common::Quantity in_order    = order.quantity_of(drug.sku()) + quantity;

        if(order_limit.has_value() && in_order > *order_limit)
            throw errors::InvalidValueError(std::format("Препарат {}: в одном заказе не больше {} уп.", drug.name(), order_limit->packs()));

        order.add_item(drug, quantity, prices_.price_of(drug));
    }

    //* Скидки не складываются, действует самая выгодная для клиента
    int OrderDesk::best_discount(const Order& order, const OrderItem& item, common::Date today) const
    {
        int best_percent = 0;

        for(const auto& discount : discounts_)
            best_percent = std::max(best_percent, discount->percent_for(order, item, today));

        return best_percent;
    }

    void OrderDesk::apply_best_discounts(Order& order, common::Date today) const
    {
        for(const OrderItem& item : order.items())
        {
            const int percent = best_discount(order, item, today);
            order.apply_discount(item.drug().sku(), percent);
        }
    }

    //* Лицензия и договор могли закончиться, пока заказ лежал черновиком, поэтому проверяются ещё раз
    void OrderDesk::check_before_confirm(const Order& order, const warehouse::Warehouse& warehouse, common::Date today) const
    {
        order.ensure_status(OrderStatus::draft);
        errors::require(!order.items().empty(), "Нельзя подтвердить пустой заказ");

        //* Сам договор здесь не нужен, важно исключение, если он не действует
        static_cast<void>(order.client().active_contract(today));

        for(const OrderItem& item : order.items())
        {
            order.client().ensure_may_buy(item.drug(), today);
            warehouse.ensure_available(item.drug(), item.quantity(), today);
        }
    }

    void OrderDesk::confirm(Order& order, warehouse::Warehouse& warehouse, common::Date today) const
    {
        check_before_confirm(order, warehouse, today);
        apply_best_discounts(order, today);

        clients::Client&    client = order.client();
        const common::Money total  = order.total();

        errors::require(total >= client.min_order_total(), "Сумма заказа меньше минимальной для этого клиента");

        //* Последний шаг, который может отказать. Наличие уже проверено, поэтому резерв ниже не сорвётся
        client.take_credit(total);

        for(const OrderItem& item : order.items())
            warehouse.reserve(order.number(), item.drug(), item.quantity(), today);

        order.confirm();
    }

    void OrderDesk::cancel(Order& order, warehouse::Warehouse& warehouse) const
    {
        const bool was_confirmed = order.status() == OrderStatus::confirmed;

        order.cancel();

        if(!was_confirmed)
            return;

        warehouse.release(order.number());
        order.client().repay_credit(order.total());
    }

    int OrderDesk::count_with_status(OrderStatus status) const noexcept
    {
        int count = 0;

        for(const auto& order : orders_)
        {
            if(order->status() == status)
                ++count;
        }

        return count;
    }

    int OrderDesk::count_in_work() const noexcept
    {
        return count_with_status(OrderStatus::confirmed)
             + count_with_status(OrderStatus::shipped)
             + count_with_status(OrderStatus::delivered);
    }
}
