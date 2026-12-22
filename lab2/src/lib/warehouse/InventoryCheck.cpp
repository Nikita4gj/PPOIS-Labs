module;

#include <string>
#include <vector>

module lab2.warehouse.InventoryCheck;

import lab2.warehouse.Warehouse;
import lab2.common.Quantity;
import lab2.errors.Errors;
import lab2.common.Date;

namespace lab2::warehouse {
    InventoryCheck::InventoryCheck(common::Date date) : date_(date)
    {}

    void InventoryCheck::record_count(const std::string& batch_number, common::Quantity counted)
    {
        if(is_applied_)
            throw errors::InvalidStateError("Инвентаризация уже закрыта");

        counted_[batch_number] = counted;
    }

    std::vector<std::string> InventoryCheck::discrepancies(const Warehouse& warehouse) const
    {
        std::vector<std::string> batch_numbers;

        for(const auto& [batch_number, counted] : counted_)
        {
            if(warehouse.on_hand(batch_number) != counted)
                batch_numbers.push_back(batch_number);
        }

        return batch_numbers;
    }

    void InventoryCheck::apply_to(Warehouse& warehouse)
    {
        if(is_applied_)
            throw errors::InvalidStateError("Инвентаризация уже закрыта");

        for(const std::string& batch_number : discrepancies(warehouse))
            warehouse.correct_stock(batch_number, counted_.at(batch_number));

        is_applied_ = true;
    }
}
