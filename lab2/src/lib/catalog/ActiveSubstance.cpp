module;

#include <utility>
#include <format>
#include <string>

module lab2.catalog.ActiveSubstance;

import lab2.errors.Errors;

namespace lab2::catalog {
    ActiveSubstance::ActiveSubstance(std::string international_name, int dose_mg)
        : international_name_(std::move(international_name)),
          dose_mg_(dose_mg)
    {
        errors::require(!international_name_.empty(), "У действующего вещества должно быть название");
        errors::require(dose_mg > 0, "Дозировка должна быть положительной");
    }

    bool ActiveSubstance::is_same_as(const ActiveSubstance& other) const noexcept
    {
        return international_name_ == other.international_name_ && dose_mg_ == other.dose_mg_;
    }

    std::string ActiveSubstance::to_string() const
    {
        return std::format("{} {} мг", international_name_, dose_mg_);
    }
}
