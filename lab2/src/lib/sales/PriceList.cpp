module;

#include <utility>
#include <format>
#include <string>
#include <vector>

module lab2.sales.PriceList;

import lab2.errors.Errors;
import lab2.catalog.Drug;
import lab2.common.Money;

namespace lab2::sales {
    PriceList::PriceList(std::string name) : name_(std::move(name))
    {
        errors::require(!name_.empty(), "У прайс-листа должно быть название");
    }

    void PriceList::set_price(const catalog::Drug& drug, common::Money purchase_price, int markup_percent)
    {
        errors::require(purchase_price.is_positive(), "Закупочная цена должна быть больше нуля");
        errors::require(markup_percent >= 0 && markup_percent <= drug.max_markup_percent(), "Надбавка выше разрешённой для этого препарата");

        const common::Money markup = purchase_price.percent(markup_percent);
        prices_[drug.sku()] = purchase_price + markup;
    }

    bool PriceList::has_price(const catalog::Drug& drug) const noexcept
    {
        return prices_.contains(drug.sku());
    }

    common::Money PriceList::price_of(const catalog::Drug& drug) const
    {
        if(!has_price(drug))
            throw errors::NotFoundError(std::format("В прайс-листе «{}» нет цены на {}", name_, drug.name()));

        return prices_.at(drug.sku());
    }

    const catalog::Drug* PriceList::cheapest(const std::vector<const catalog::Drug*>& drugs) const
    {
        const catalog::Drug* best = nullptr;

        for(const catalog::Drug* drug : drugs)
        {
            if(!has_price(*drug))
                continue;

            if(best == nullptr || price_of(*drug) < price_of(*best))
                best = drug;
        }

        return best;
    }
}
