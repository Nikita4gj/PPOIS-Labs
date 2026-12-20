module;

#include <cstdint>
#include <string>

export module lab2.catalog.DosageForm;

export namespace lab2::catalog {
    enum class FormKind : std::uint8_t
    { tablets, solution, ointment, vaccine };

    [[nodiscard]] std::string to_string(FormKind kind);

    class DosageForm
    {
        public:
            //* Константы

            //* Если препарат нельзя греть выше этой температуры, ему нужен холодильник
            static constexpr double COLD_STORAGE_LIMIT = 8.0;

            //* Создание и копирование

            DosageForm(FormKind kind, int units_per_pack, double min_celsius, double max_celsius);

            //* Методы

            [[nodiscard]] bool        needs_cold          ()               const noexcept;
            [[nodiscard]] bool        accepts_temperature (double celsius) const noexcept;
            [[nodiscard]] std::string to_string           ()               const;

        private:
            //* Поля

            FormKind kind_;
            int      units_per_pack_;
            double   min_celsius_;
            double   max_celsius_;
    };
}
