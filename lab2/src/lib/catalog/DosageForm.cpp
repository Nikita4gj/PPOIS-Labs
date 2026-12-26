module;

#include <format>
#include <string>

module lab2.catalog.DosageForm;

import lab2.errors.Errors;

namespace lab2::catalog {
    std::string to_string(FormKind kind)
    {
        switch(kind)
        {
            case FormKind::solution: return "раствор";
            case FormKind::ointment: return "мазь";
            case FormKind::vaccine:  return "вакцина";
            default:                 return "таблетки";
        }
    }

    DosageForm::DosageForm(FormKind kind, int units_per_pack, double min_celsius, double max_celsius)
        : kind_(kind),
          units_per_pack_(units_per_pack),
          min_celsius_(min_celsius),
          max_celsius_(max_celsius)
    {
        errors::require(units_per_pack > 0, "В упаковке должна быть хотя бы одна единица");
        errors::require(min_celsius < max_celsius, "Нижняя граница температуры должна быть меньше верхней");
    }

    bool DosageForm::needs_cold() const noexcept
    {
        return max_celsius_ <= COLD_STORAGE_LIMIT;
    }

    bool DosageForm::accepts_temperature(double celsius) const noexcept
    {
        return min_celsius_ <= celsius && celsius <= max_celsius_;
    }

    std::string DosageForm::to_string() const
    {
        return std::format("{} №{}", catalog::to_string(kind_), units_per_pack_);
    }
}
