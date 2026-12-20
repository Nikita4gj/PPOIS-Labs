module;

#include <optional>
#include <cstdint>
#include <string>

export module lab2.catalog.Drug;

import lab2.catalog.ActiveSubstance;
import lab2.catalog.Manufacturer;
import lab2.catalog.DosageForm;
import lab2.common.Quantity;
import lab2.common.Date;

export namespace lab2::catalog {
    //* Условия хранения: обычная зона, холодильник или сейф
    enum class StorageKind : std::uint8_t
    { room, cold, safe };

    enum class LicenseKind : std::uint8_t
    { pharmacy, controlled };

    [[nodiscard]] std::string to_string(StorageKind kind);
    [[nodiscard]] std::string to_string(LicenseKind kind);

    //* Наследники отличаются тем, где препарат хранят, кому и на каких условиях продают
    class Drug
    {
        public:
            //* Создание и копирование

            Drug(std::string sku, std::string name, ActiveSubstance substance, DosageForm form, Manufacturer manufacturer);

            //* Копия через базовый класс потеряла бы часть наследника, поэтому копирование запрещено
            Drug            (const Drug&) = delete;
            Drug& operator= (const Drug&) = delete;

            virtual ~Drug() = default;

            //* Доступ

            [[nodiscard]] const std::string&     sku          () const noexcept { return sku_; }
            [[nodiscard]] const std::string&     name         () const noexcept { return name_; }
            [[nodiscard]] const DosageForm&      form         () const noexcept { return form_; }
            [[nodiscard]] const Manufacturer&    manufacturer () const noexcept { return manufacturer_; }

            //* Методы

            [[nodiscard]] virtual std::string                     sale_note          () const = 0;
            [[nodiscard]] virtual int                             max_markup_percent () const noexcept = 0;
            [[nodiscard]] virtual std::optional<LicenseKind>      required_license   () const noexcept = 0;

            //* Ниже поведение по умолчанию, его переопределяет только препарат строгого учёта
            [[nodiscard]] virtual StorageKind                     storage_kind       () const noexcept;
            [[nodiscard]] virtual std::optional<common::Quantity> order_limit        () const;
            [[nodiscard]] virtual bool                            is_returnable      () const noexcept;

            [[nodiscard]] bool                                    is_analog_of       (const Drug& other) const noexcept;
            [[nodiscard]] std::string                             label              () const;

        private:
            //* Поля

            std::string     sku_;
            std::string     name_;
            ActiveSubstance substance_;
            DosageForm      form_;
            Manufacturer    manufacturer_;
    };

    class OverTheCounterDrug final : public Drug
    {
        public:
            //* Создание и копирование

            OverTheCounterDrug(std::string sku, std::string name, ActiveSubstance substance, DosageForm form,
                               Manufacturer manufacturer, int min_age);

            //* Методы

            [[nodiscard]] std::string                sale_note          () const override;
            [[nodiscard]] int                        max_markup_percent () const noexcept override;
            [[nodiscard]] std::optional<LicenseKind> required_license   () const noexcept override;

            [[nodiscard]] bool                       is_allowed_for_age (int age) const noexcept;

        private:
            //* Поля

            int min_age_;
    };

    class PrescriptionDrug final : public Drug
    {
        public:
            //* Создание и копирование

            PrescriptionDrug(std::string sku, std::string name, ActiveSubstance substance, DosageForm form,
                             Manufacturer manufacturer, int recipe_valid_days, int packs_per_recipe);

            //* Методы

            [[nodiscard]] std::string                sale_note          () const override;
            [[nodiscard]] int                        max_markup_percent () const noexcept override;
            [[nodiscard]] std::optional<LicenseKind> required_license   () const noexcept override;

            [[nodiscard]] bool                       is_recipe_valid    (common::Date issued, common::Date today) const;
            [[nodiscard]] int                        recipes_needed     (common::Quantity quantity)               const;

        private:
            //* Поля

            int recipe_valid_days_;
            int packs_per_recipe_;
    };

    //* Препарат строгого учёта: только сейф, особая лицензия, предел на заказ, без возврата
    class ControlledDrug final : public Drug
    {
        public:
            //* Создание и копирование

            ControlledDrug(std::string sku, std::string name, ActiveSubstance substance, DosageForm form,
                           Manufacturer manufacturer, std::string control_list, common::Quantity max_packs_per_order);

            //* Методы

            [[nodiscard]] std::string                     sale_note          () const override;
            [[nodiscard]] int                             max_markup_percent () const noexcept override;
            [[nodiscard]] std::optional<LicenseKind>      required_license   () const noexcept override;
            [[nodiscard]] StorageKind                     storage_kind       () const noexcept override;
            [[nodiscard]] std::optional<common::Quantity> order_limit        () const override;
            [[nodiscard]] bool                            is_returnable      () const noexcept override;

        private:
            //* Поля

            std::string      control_list_;
            common::Quantity max_packs_per_order_;
    };
}
