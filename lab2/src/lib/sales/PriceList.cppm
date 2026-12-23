module;

#include <string>
#include <vector>
#include <map>

export module lab2.sales.PriceList;

import lab2.catalog.Drug;
import lab2.common.Money;

export namespace lab2::sales {
    class PriceList
    {
        public:
            //* Создание и копирование

            explicit PriceList(std::string name);

            //* Доступ

            [[nodiscard]] const std::string& name() const noexcept { return name_; }

            //* Методы

            //* Цена это закупка плюс надбавка, предел надбавки задаёт сам препарат
            void                               set_price (const catalog::Drug& drug, common::Money purchase_price, int markup_percent);
            [[nodiscard]] bool                 has_price (const catalog::Drug& drug) const noexcept;
            [[nodiscard]] common::Money        price_of  (const catalog::Drug& drug) const;

            //* Самый дешёвый из препаратов с ценой, nullptr, если цены нет ни у одного
            [[nodiscard]] const catalog::Drug* cheapest  (const std::vector<const catalog::Drug*>& drugs) const;

        private:
            //* Поля

            std::string                          name_;
            std::map<std::string, common::Money> prices_;
    };
}
