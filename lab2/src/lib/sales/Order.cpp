module;

#include <utility>
#include <format>
#include <string>
#include <vector>
#include <array>

module lab2.sales.Order;

import lab2.common.Quantity;
import lab2.sales.OrderItem;
import lab2.clients.Client;
import lab2.errors.Errors;
import lab2.catalog.Drug;
import lab2.common.Money;
import lab2.common.Date;

namespace lab2::sales {
    namespace {
        struct Transition
        {
            OrderStatus from;
            OrderStatus to;
        };

        //* Конечный автомат заказа: перехода, которого здесь нет, не бывает
        constexpr std::array ALLOWED_TRANSITIONS
        {
            Transition{ .from = OrderStatus::draft,     .to = OrderStatus::confirmed },
            Transition{ .from = OrderStatus::draft,     .to = OrderStatus::cancelled },
            Transition{ .from = OrderStatus::confirmed, .to = OrderStatus::shipped   },
            Transition{ .from = OrderStatus::confirmed, .to = OrderStatus::cancelled },
            Transition{ .from = OrderStatus::shipped,   .to = OrderStatus::delivered },
            Transition{ .from = OrderStatus::delivered, .to = OrderStatus::closed    },
        };

        bool is_transition_allowed(OrderStatus from, OrderStatus to) noexcept
        {
            for(const Transition& transition : ALLOWED_TRANSITIONS)
            {
                if(transition.from == from && transition.to == to)
                    return true;
            }

            return false;
        }
    }

    std::string to_string(OrderStatus status)
    {
        switch(status)
        {
            case OrderStatus::draft:     return "черновик";
            case OrderStatus::confirmed: return "подтверждён";
            case OrderStatus::shipped:   return "отгружен";
            case OrderStatus::delivered: return "доставлен";
            case OrderStatus::closed:    return "закрыт";
            default:                     return "отменён";
        }
    }

    Order::Order(std::string number, clients::Client& client, common::Date created)
        : number_(std::move(number)),
          client_(&client),
          created_(created)
    {
        errors::require(!number_.empty(), "У заказа должен быть номер");
    }

    void Order::change_status(OrderStatus next)
    {
        if(!is_transition_allowed(status_, next))
            throw errors::InvalidStateError(std::format("Заказ {}: переход из статуса «{}» в «{}» запрещён",
                                                        number_, sales::to_string(status_), sales::to_string(next)));

        status_ = next;
    }

    void Order::ensure_status(OrderStatus expected) const
    {
        if(status_ != expected)
            throw errors::InvalidStateError(std::format("Заказ {} в статусе «{}», а нужен «{}»",
                                                        number_, sales::to_string(status_), sales::to_string(expected)));
    }

    void Order::ensure_draft() const
    {
        ensure_status(OrderStatus::draft);
    }

    OrderItem* Order::find_item(const std::string& sku) noexcept
    {
        for(OrderItem& item : items_)
        {
            if(item.drug().sku() == sku)
                return &item;
        }

        return nullptr;
    }

    const OrderItem& Order::item(const std::string& sku) const
    {
        for(const OrderItem& item : items_)
        {
            if(item.drug().sku() == sku)
                return item;
        }

        throw errors::NotFoundError(std::format("В заказе {} нет препарата {}", number_, sku));
    }

    void Order::add_item(const catalog::Drug& drug, common::Quantity quantity, common::Money unit_price)
    {
        ensure_draft();

        OrderItem* existing = find_item(drug.sku());

        //* Повторное добавление увеличивает позицию, цена остаётся той, по которой её добавили впервые
        if(existing != nullptr)
            existing->increase(quantity);
        else
            items_.emplace_back(drug, quantity, unit_price);
    }

    void Order::remove_item(const std::string& sku)
    {
        ensure_draft();

        const auto is_same_drug  = [&sku](const OrderItem& item) noexcept { return item.drug().sku() == sku; };
        const auto removed_count = std::erase_if(items_, is_same_drug);

        if(removed_count == 0)
            throw errors::NotFoundError(std::format("В заказе {} нет препарата {}", number_, sku));
    }

    void Order::apply_discount(const std::string& sku, int percent)
    {
        ensure_draft();

        OrderItem* item = find_item(sku);

        if(item == nullptr)
            throw errors::NotFoundError(std::format("В заказе {} нет препарата {}", number_, sku));

        item->apply_discount(percent);
    }

    common::Quantity Order::quantity_of(const std::string& sku) const noexcept
    {
        for(const OrderItem& item : items_)
        {
            if(item.drug().sku() == sku)
                return item.quantity();
        }

        return common::Quantity();
    }

    common::Quantity Order::total_packs() const
    {
        common::Quantity total;

        for(const OrderItem& item : items_)
            total += item.quantity();

        return total;
    }

    common::Money Order::total() const
    {
        common::Money total;

        for(const OrderItem& item : items_)
            total += item.total();

        return total;
    }

    std::vector<const catalog::Drug*> Order::drugs() const
    {
        std::vector<const catalog::Drug*> result;
        result.reserve(items_.size());

        for(const OrderItem& item : items_)
            result.push_back(&item.drug());

        return result;
    }

    void Order::confirm()
    {
        errors::require(!items_.empty(), "Нельзя подтвердить пустой заказ");

        change_status(OrderStatus::confirmed);
    }

    void Order::mark_shipped()
    {
        change_status(OrderStatus::shipped);
    }

    void Order::mark_delivered(common::Date today)
    {
        change_status(OrderStatus::delivered);

        delivered_on_ = today;
    }

    void Order::close()
    {
        change_status(OrderStatus::closed);
    }

    void Order::cancel()
    {
        change_status(OrderStatus::cancelled);
    }

    int Order::days_since_delivery(common::Date today) const
    {
        if(!delivered_on_.has_value())
            throw errors::InvalidStateError(std::format("Заказ {} ещё не доставлен", number_));

        return delivered_on_->days_until(today);
    }

    void Order::register_return(const std::string& sku, common::Quantity quantity)
    {
        ensure_status(OrderStatus::closed);

        OrderItem* item = find_item(sku);

        if(item == nullptr)
            throw errors::NotFoundError(std::format("В заказе {} нет препарата {}", number_, sku));

        item->register_return(quantity);
    }
}
