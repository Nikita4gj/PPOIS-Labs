module;

#include <string>

export module lab2.catalog.ActiveSubstance;

export namespace lab2::catalog {
    class ActiveSubstance
    {
        public:
            //* Создание и копирование

            ActiveSubstance(std::string international_name, int dose_mg);

            //* Методы

            [[nodiscard]] bool        is_same_as (const ActiveSubstance& other) const noexcept;
            [[nodiscard]] std::string to_string  ()                             const;

        private:
            //* Поля

            std::string international_name_;
            int         dose_mg_;
    };
}
