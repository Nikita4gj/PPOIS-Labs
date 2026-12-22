module;

#include <string>
#include <vector>
#include <map>

export module lab2.warehouse.InventoryCheck;

import lab2.warehouse.Warehouse;
import lab2.common.Quantity;
import lab2.common.Date;

export namespace lab2::warehouse {
    //* Инвентаризация: пересчитанные остатки сравниваются с учётными и один раз переносятся на склад
    class InventoryCheck
    {
        public:
            //* Создание и копирование

            explicit InventoryCheck(common::Date date);

            //* Доступ

            [[nodiscard]] common::Date date() const noexcept { return date_; }

            //* Методы

            void                                   record_count  (const std::string& batch_number, common::Quantity counted);
            [[nodiscard]] std::vector<std::string> discrepancies (const Warehouse& warehouse) const;
            void                                   apply_to      (Warehouse& warehouse);

        private:
            //* Поля

            common::Date                            date_;
            std::map<std::string, common::Quantity> counted_;
            bool                                    is_applied_ = false;
    };
}
