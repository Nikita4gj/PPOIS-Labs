module;

#include <string_view>
#include <utility>
#include <format>
#include <memory>
#include <string>
#include <vector>

module lab2.catalog.DrugCatalog;

import lab2.errors.Errors;
import lab2.catalog.Drug;

namespace lab2::catalog {
    void DrugCatalog::add(std::unique_ptr<Drug> drug)
    {
        errors::require(drug != nullptr, "В каталог нельзя добавить пустой препарат");

        if(contains(drug->sku()))
            throw errors::DuplicateError(std::format("Препарат с артикулом {} уже есть в каталоге", drug->sku()));

        drugs_.push_back(std::move(drug));
    }

    bool DrugCatalog::contains(const std::string& sku) const noexcept
    {
        for(const auto& drug : drugs_)
        {
            if(drug->sku() == sku)
                return true;
        }

        return false;
    }

    const Drug& DrugCatalog::find(const std::string& sku) const
    {
        for(const auto& drug : drugs_)
        {
            if(drug->sku() == sku)
                return *drug;
        }

        throw errors::NotFoundError(std::format("В каталоге нет препарата с артикулом {}", sku));
    }

    std::vector<const Drug*> DrugCatalog::find_analogs(const Drug& drug) const
    {
        std::vector<const Drug*> analogs;

        for(const auto& candidate : drugs_)
        {
            if(candidate->is_analog_of(drug))
                analogs.push_back(candidate.get());
        }

        return analogs;
    }

    std::vector<const Drug*> DrugCatalog::search_by_name(std::string_view part) const
    {
        std::vector<const Drug*> found;

        for(const auto& drug : drugs_)
        {
            if(drug->name().find(part) != std::string::npos)
                found.push_back(drug.get());
        }

        return found;
    }
}
