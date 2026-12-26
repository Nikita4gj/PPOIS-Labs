module;

#include <optional>
#include <utility>
#include <format>
#include <string>

module lab2.catalog.Drug;

import lab2.catalog.ActiveSubstance;
import lab2.catalog.Manufacturer;
import lab2.catalog.DosageForm;
import lab2.common.DatePeriod;
import lab2.common.Quantity;
import lab2.errors.Errors;
import lab2.common.Date;

namespace lab2::catalog {
    namespace {
        //* Предельная оптовая надбавка: чем строже контроль, тем она ниже
        constexpr int OVER_THE_COUNTER_MARKUP = 30;
        constexpr int PRESCRIPTION_MARKUP     = 20;
        constexpr int CONTROLLED_MARKUP       = 10;
    }

    std::string to_string(StorageKind kind)
    {
        switch(kind)
        {
            case StorageKind::cold: return "холодильник";
            case StorageKind::safe: return "сейф";
            default:                return "обычная зона";
        }
    }

    std::string to_string(LicenseKind kind)
    {
        return kind == LicenseKind::controlled ? "оборот препаратов строгого учёта" : "фармацевтическая деятельность";
    }

    Drug::Drug(std::string sku, std::string name, ActiveSubstance substance, DosageForm form, Manufacturer manufacturer)
        : sku_(std::move(sku)),
          name_(std::move(name)),
          substance_(std::move(substance)),
          form_(form),
          manufacturer_(std::move(manufacturer))
    {
        errors::require(!sku_.empty() && !name_.empty(), "У препарата должны быть артикул и название");
    }

    StorageKind Drug::storage_kind() const noexcept
    {
        return form_.needs_cold() ? StorageKind::cold : StorageKind::room;
    }

    std::optional<common::Quantity> Drug::order_limit() const
    {
        return std::nullopt;
    }

    bool Drug::is_returnable() const noexcept
    {
        return true;
    }

    bool Drug::is_analog_of(const Drug& other) const noexcept
    {
        return sku_ != other.sku_ && substance_.is_same_as(other.substance_);
    }

    std::string Drug::label() const
    {
        return std::format("{} ({}, {})", name_, substance_.to_string(), form_.to_string());
    }

    OverTheCounterDrug::OverTheCounterDrug(std::string sku, std::string name, ActiveSubstance substance, DosageForm form,
                                           Manufacturer manufacturer, int min_age)
        : Drug(std::move(sku), std::move(name), std::move(substance), form, std::move(manufacturer)),
          min_age_(min_age)
    {
        errors::require(min_age >= 0, "Возраст не может быть отрицательным");
    }

    std::string OverTheCounterDrug::sale_note() const
    {
        return std::format("без рецепта, с {} лет", min_age_);
    }

    int OverTheCounterDrug::max_markup_percent() const noexcept
    {
        return OVER_THE_COUNTER_MARKUP;
    }

    std::optional<LicenseKind> OverTheCounterDrug::required_license() const noexcept
    {
        return std::nullopt;
    }

    bool OverTheCounterDrug::is_allowed_for_age(int age) const noexcept
    {
        return age >= min_age_;
    }

    PrescriptionDrug::PrescriptionDrug(std::string sku, std::string name, ActiveSubstance substance, DosageForm form,
                                       Manufacturer manufacturer, int recipe_valid_days, int packs_per_recipe)
        : Drug(std::move(sku), std::move(name), std::move(substance), form, std::move(manufacturer)),
          recipe_valid_days_(recipe_valid_days),
          packs_per_recipe_(packs_per_recipe)
    {
        errors::require(recipe_valid_days > 0, "Рецепт должен действовать хотя бы один день");
        errors::require(packs_per_recipe > 0, "По рецепту должна отпускаться хотя бы одна упаковка");
    }

    std::string PrescriptionDrug::sale_note() const
    {
        return std::format("по рецепту, до {} уп., рецепт действует {} дн.", packs_per_recipe_, recipe_valid_days_);
    }

    int PrescriptionDrug::max_markup_percent() const noexcept
    {
        return PRESCRIPTION_MARKUP;
    }

    std::optional<LicenseKind> PrescriptionDrug::required_license() const noexcept
    {
        return LicenseKind::pharmacy;
    }

    bool PrescriptionDrug::is_recipe_valid(common::Date issued, common::Date today) const
    {
        const common::DatePeriod recipe_period(issued, issued.plus_days(recipe_valid_days_));

        return recipe_period.contains(today);
    }

    int PrescriptionDrug::recipes_needed(common::Quantity quantity) const
    {
        return quantity.boxes_needed(packs_per_recipe_);
    }

    ControlledDrug::ControlledDrug(std::string sku, std::string name, ActiveSubstance substance, DosageForm form,
                                   Manufacturer manufacturer, std::string control_list, common::Quantity max_packs_per_order)
        : Drug(std::move(sku), std::move(name), std::move(substance), form, std::move(manufacturer)),
          control_list_(std::move(control_list)),
          max_packs_per_order_(max_packs_per_order)
    {
        errors::require(!control_list_.empty(), "Нужно указать список строгого учёта");
        errors::require(!max_packs_per_order.is_zero(), "Предел на заказ должен быть больше нуля");
        errors::require(!form.needs_cold(), "Сейф не охлаждается: препарат строгого учёта не может требовать холода");
    }

    std::string ControlledDrug::sale_note() const
    {
        return std::format("строгий учёт, {}, до {} уп. в заказе", control_list_, max_packs_per_order_.packs());
    }

    int ControlledDrug::max_markup_percent() const noexcept
    {
        return CONTROLLED_MARKUP;
    }

    std::optional<LicenseKind> ControlledDrug::required_license() const noexcept
    {
        return LicenseKind::controlled;
    }

    StorageKind ControlledDrug::storage_kind() const noexcept
    {
        return StorageKind::safe;
    }

    std::optional<common::Quantity> ControlledDrug::order_limit() const
    {
        return max_packs_per_order_;
    }

    bool ControlledDrug::is_returnable() const noexcept
    {
        return false;
    }
}
