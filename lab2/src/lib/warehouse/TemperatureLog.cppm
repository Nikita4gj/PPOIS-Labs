module;

#include <optional>
#include <vector>

export module lab2.warehouse.TemperatureLog;

export namespace lab2::warehouse {
    class TemperatureLog
    {
        private:
            //* Методы

            [[nodiscard]] bool is_allowed(double celsius) const noexcept;

        public:
            //* Создание и копирование

            TemperatureLog(double min_celsius, double max_celsius);

            //* Методы

            void                                record           (double celsius);

            //* Пустой журнал значит, что условия не подтверждены, поэтому false
            [[nodiscard]] bool                  is_in_range      () const noexcept;
            [[nodiscard]] int                   violations_count () const noexcept;

            //* nullopt, если замеров ещё не было
            [[nodiscard]] std::optional<double> average          () const;
            void                                clear            () noexcept;

        private:
            //* Поля

            double              min_celsius_;
            double              max_celsius_;
            std::vector<double> readings_;
    };
}
