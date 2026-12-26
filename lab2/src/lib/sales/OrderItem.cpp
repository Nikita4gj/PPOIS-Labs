module;

#include <format>

module lab2.sales.OrderItem;

import lab2.common.Quantity;
import lab2.errors.Errors;
import lab2.catalog.Drug;
import lab2.common.Money;

namespace lab2::sales {
    OrderItem::OrderItem(const catalog::Drug& drug, common::Quantity quantity, common::Money unit_price)
        : drug_(&drug),
          quantity_(quantity),
          unit_price_(unit_price)
    {
        errors::require(!quantity.is_zero(), "В позиции заказа должна быть хотя бы одна упаковка");
        errors::require(unit_price.is_positive(), "Цена должна быть больше нуля");
    }

    void OrderItem::increase(common::Quantity quantity)
    {
        quantity_ += quantity;
    }

    void OrderItem::apply_discount(int percent)
    {
        errors::require(common::is_percent(percent), "Скидка должна быть от 0 до 100 процентов");

        discount_percent_ = percent;
    }

    common::Money OrderItem::cost_of(common::Quantity quantity) const
    {
        const common::Money discounted_price = unit_price_.percent(common::FULL_PERCENT - discount_percent_);

        return discounted_price.times(quantity.packs());
    }

    common::Money OrderItem::total() const
    {
        return cost_of(quantity_);
    }

    common::Quantity OrderItem::returnable() const
    {
        return quantity_ - returned_;
    }

    void OrderItem::register_return(common::Quantity quantity)
    {
        if(quantity > returnable())
            throw errors::ReturnError(std::format("Вернуть можно не больше {} уп.", returnable().packs()));

        returned_ += quantity;
    }
}
