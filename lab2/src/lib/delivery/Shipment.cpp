module;

#include <utility>
#include <format>
#include <string>
#include <vector>

module lab2.delivery.Shipment;

import lab2.warehouse.Reservation;
import lab2.delivery.Vehicle;
import lab2.common.Quantity;
import lab2.delivery.Route;
import lab2.staff.Employee;
import lab2.errors.Errors;
import lab2.common.Date;

namespace lab2::delivery {
    Shipment::Shipment(std::string number, std::string order_number, Route route, std::vector<warehouse::Reservation> lots)
        : number_(std::move(number)),
          order_number_(std::move(order_number)),
          route_(std::move(route)),
          lots_(std::move(lots))
    {
        errors::require(!number_.empty() && !order_number_.empty(), "У отгрузки должны быть номер и номер заказа");
        errors::require(!lots_.empty(), "Нельзя отправить пустую отгрузку");
    }

    void Shipment::dispatch(Vehicle& vehicle, staff::Driver& driver, common::Date today)
    {
        if(status_ != ShipmentStatus::loading)
            throw errors::InvalidStateError(std::format("Отгрузка {} уже отправлена", number_));

        driver.ensure_can_drive(today, route_.travel_hours());
        vehicle.start_trip();
        driver.start_trip(today, route_.travel_hours());

        vehicle_plate_ = vehicle.plate_number();
        driver_id_     = driver.id();
        status_        = ShipmentStatus::in_transit;
    }

    void Shipment::complete(Vehicle& vehicle, staff::Driver& driver)
    {
        if(status_ != ShipmentStatus::in_transit)
            throw errors::InvalidStateError(std::format("Отгрузка {} не в пути", number_));

        vehicle.finish_trip(route_.distance_km());
        driver.finish_trip(route_.distance_km());
        status_ = ShipmentStatus::delivered;
    }

    common::Quantity Shipment::total_packs() const
    {
        common::Quantity total;

        for(const warehouse::Reservation& lot : lots_)
            total += lot.quantity();

        return total;
    }

    common::Quantity Shipment::packs_from_batch(const std::string& batch_number) const
    {
        common::Quantity total;

        for(const warehouse::Reservation& lot : lots_)
        {
            if(lot.is_from_batch(batch_number))
                total += lot.quantity();
        }

        return total;
    }
}
