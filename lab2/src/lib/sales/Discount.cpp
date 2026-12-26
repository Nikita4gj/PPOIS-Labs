module;

#include <algorithm>
#include <utility>
#include <string>

module lab2.sales.Discount;

import lab2.clients.Contract;
import lab2.common.Quantity;
import lab2.sales.OrderItem;
import lab2.errors.Errors;
import lab2.common.Money;
import lab2.common.Date;
import lab2.sales.Order;

namespace lab2::sales {
    Discount::Discount(std::string name) : name_(std::move(name))
    {
        errors::require(!name_.empty(), "У скидки должно быть название");
    }

    VolumeDiscount::VolumeDiscount(std::string name, common::Quantity threshold, int percent)
        : Discount(std::move(name)),
          threshold_(threshold),
          percent_(percent)
    {
        errors::require(common::is_percent(percent), "Скидка должна быть от 0 до 100 процентов");
    }

    int VolumeDiscount::percent_for(const Order&, const OrderItem& item, common::Date) const
    {
        return item.quantity() >= threshold_ ? percent_ : 0;
    }

    ContractDiscount::ContractDiscount(std::string name, int max_percent)
        : Discount(std::move(name)),
          max_percent_(max_percent)
    {
        errors::require(common::is_percent(max_percent), "Предел скидки должен быть от 0 до 100 процентов");
    }

    int ContractDiscount::percent_for(const Order& order, const OrderItem&, common::Date today) const
    {
        const clients::Contract& contract = order.client().active_contract(today);

        return std::min(contract.discount_percent(), max_percent_);
    }
}
