module;

#include <string>
#include <vector>

export module lab2.delivery.Vehicle;

import lab2.common.Quantity;
import lab2.delivery.Route;
import lab2.catalog.Drug;
import lab2.common.Money;

export namespace lab2::delivery {
    //* Машины отличаются тем, что в них можно везти, и ценой километра
    class Vehicle
    {
        public:
            //* Константы

            static constexpr int SERVICE_INTERVAL_KM = 15'000;

            //* Создание и копирование

            Vehicle(std::string plate_number, common::Quantity capacity);

            Vehicle            (const Vehicle&) = delete;
            Vehicle& operator= (const Vehicle&) = delete;

            virtual ~Vehicle() = default;

            //* Доступ

            [[nodiscard]] const std::string& plate_number () const noexcept { return plate_number_; }
            [[nodiscard]] bool               is_on_trip   () const noexcept { return is_on_trip_; }

            //* Методы

            [[nodiscard]] virtual bool          can_carry   (const catalog::Drug& drug) const noexcept = 0;
            [[nodiscard]] virtual common::Money cost_per_km () const = 0;

            [[nodiscard]] bool          can_carry_all    (const std::vector<const catalog::Drug*>& drugs) const noexcept;
            [[nodiscard]] bool          can_fit          (common::Quantity quantity) const noexcept;
            [[nodiscard]] common::Money trip_cost        (const Route& route) const;
            void                        start_trip       ();
            void                        finish_trip      (int distance_km);
            [[nodiscard]] bool          needs_service    () const noexcept;
            void                        complete_service () noexcept;

        private:
            //* Поля

            std::string      plate_number_;
            common::Quantity capacity_;
            int              km_since_service_ = 0;
            bool             is_on_trip_       = false;
    };

    class Van final : public Vehicle
    {
        public:
            //* Создание и копирование

            Van(std::string plate_number, common::Quantity capacity, bool has_safe_box);

            //* Методы

            [[nodiscard]] bool          can_carry   (const catalog::Drug& drug) const noexcept override;
            [[nodiscard]] common::Money cost_per_km () const override;

        private:
            //* Поля

            bool has_safe_box_;
    };

    //* Рефрижератор: есть холодный и обычный отсеки, но нет сейфа
    class RefrigeratedTruck final : public Vehicle
    {
        public:
            //* Создание и копирование

            RefrigeratedTruck(std::string plate_number, common::Quantity capacity, double cabin_celsius);

            //* Методы

            [[nodiscard]] bool          can_carry             (const catalog::Drug& drug) const noexcept override;
            [[nodiscard]] common::Money cost_per_km           () const override;
            void                        set_cabin_temperature (double celsius);
            void                        report_cooling_fault  () noexcept;
            void                        repair_cooling        () noexcept;

        private:
            //* Поля

            double cabin_celsius_;
            bool   is_cooling_broken_ = false;
    };
}
