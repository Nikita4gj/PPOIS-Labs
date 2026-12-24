module;

#include <cstdint>
#include <string>
#include <vector>

export module lab2.delivery.Shipment;

import lab2.warehouse.Reservation;
import lab2.delivery.Vehicle;
import lab2.common.Quantity;
import lab2.delivery.Route;
import lab2.staff.Employee;
import lab2.common.Date;

export namespace lab2::delivery {
    enum class ShipmentStatus : std::uint8_t
    { loading, in_transit, delivered };

    //* Хранит номера машины и водителя, а не указатели: водителя могут уволить, а история останется
    class Shipment
    {
        public:
            //* Создание и копирование

            Shipment(std::string number, std::string order_number, Route route, std::vector<warehouse::Reservation> lots);

            //* Доступ

            [[nodiscard]] const std::string& number        () const noexcept { return number_; }
            [[nodiscard]] const std::string& order_number  () const noexcept { return order_number_; }
            [[nodiscard]] const Route&       route         () const noexcept { return route_; }
            [[nodiscard]] const std::string& vehicle_plate () const noexcept { return vehicle_plate_; }
            [[nodiscard]] const std::string& driver_id     () const noexcept { return driver_id_; }
            [[nodiscard]] ShipmentStatus     status        () const noexcept { return status_; }

            //* Методы

            void                           dispatch         (Vehicle& vehicle, staff::Driver& driver, common::Date today);
            void                           complete         (Vehicle& vehicle, staff::Driver& driver);
            [[nodiscard]] common::Quantity total_packs      () const;
            [[nodiscard]] common::Quantity packs_from_batch (const std::string& batch_number) const;

        private:
            //* Поля

            std::string                         number_;
            std::string                         order_number_;
            Route                               route_;
            std::vector<warehouse::Reservation> lots_;
            std::string                         vehicle_plate_;
            std::string                         driver_id_;
            ShipmentStatus                      status_ = ShipmentStatus::loading;
    };
}
