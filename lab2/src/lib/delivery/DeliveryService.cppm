module;

#include <memory>
#include <string>
#include <vector>

export module lab2.delivery.DeliveryService;

import lab2.common.DocumentNumerator;
import lab2.warehouse.Reservation;
import lab2.delivery.Shipment;
import lab2.delivery.Vehicle;
import lab2.common.Quantity;
import lab2.delivery.Route;
import lab2.staff.Employee;
import lab2.catalog.Drug;
import lab2.common.Date;

export namespace lab2::delivery {
    //* Владеет машинами и историей отгрузок
    class DeliveryService
    {
        private:
            //* Методы

            [[nodiscard]] Vehicle&  find_vehicle      (const std::string& plate_number) const;
            [[nodiscard]] Shipment& shipment_of_order (const std::string& order_number);

        public:
            //* Создание и копирование

            DeliveryService();

            //* Доступ

            [[nodiscard]] const std::vector<std::unique_ptr<Vehicle>>& vehicles  () const noexcept { return vehicles_; }
            [[nodiscard]] const std::vector<Shipment>&                 shipments () const noexcept { return shipments_; }

            //* Методы

            void                           add_vehicle        (std::unique_ptr<Vehicle> vehicle);

            //* Первая свободная исправная машина, которая подходит по условиям перевозки и вместимости
            [[nodiscard]] Vehicle&         pick_vehicle       (const std::vector<const catalog::Drug*>& drugs, common::Quantity total) const;
            void                           dispatch           (const std::string& order_number, Route route, std::vector<warehouse::Reservation> lots,
                                                               Vehicle& vehicle, staff::Driver& driver, common::Date today);
            [[nodiscard]] const Shipment&  find_shipment      (const std::string& order_number) const;
            void                           complete           (const std::string& order_number, staff::Driver& driver);
            [[nodiscard]] common::Quantity packs_shipped_from (const std::string& batch_number) const;
            int                            service_vehicles   ();

        private:
            //* Поля

            std::vector<std::unique_ptr<Vehicle>> vehicles_;
            std::vector<Shipment>                 shipments_;
            common::DocumentNumerator             shipment_numbers_;
    };
}
