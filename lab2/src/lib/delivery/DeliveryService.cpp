module;

#include <utility>
#include <format>
#include <memory>
#include <string>
#include <vector>

module lab2.delivery.DeliveryService;

import lab2.warehouse.Reservation;
import lab2.delivery.Shipment;
import lab2.delivery.Vehicle;
import lab2.common.Quantity;
import lab2.delivery.Route;
import lab2.staff.Employee;
import lab2.errors.Errors;
import lab2.catalog.Drug;
import lab2.common.Date;

namespace lab2::delivery {
    DeliveryService::DeliveryService() : shipment_numbers_("ОТГ")
    {}

    void DeliveryService::add_vehicle(std::unique_ptr<Vehicle> vehicle)
    {
        errors::require(vehicle != nullptr, "Нельзя добавить пустую машину");

        for(const auto& existing : vehicles_)
        {
            if(existing->plate_number() == vehicle->plate_number())
                throw errors::DuplicateError(std::format("Машина {} уже в парке", vehicle->plate_number()));
        }

        vehicles_.push_back(std::move(vehicle));
    }

    Vehicle& DeliveryService::find_vehicle(const std::string& plate_number) const
    {
        for(const auto& vehicle : vehicles_)
        {
            if(vehicle->plate_number() == plate_number)
                return *vehicle;
        }

        throw errors::NotFoundError(std::format("Машины {} нет в парке", plate_number));
    }

    Vehicle& DeliveryService::pick_vehicle(const std::vector<const catalog::Drug*>& drugs, common::Quantity total) const
    {
        bool has_suitable_conditions = false;

        for(const auto& vehicle : vehicles_)
        {
            if(vehicle->is_on_trip() || vehicle->needs_service() || !vehicle->can_carry_all(drugs))
                continue;

            if(vehicle->can_fit(total))
                return *vehicle;

            has_suitable_conditions = true;
        }

        if(has_suitable_conditions)
            throw errors::CapacityError(std::format("Груз в {} уп. не помещается ни в одну подходящую машину", total.packs()));

        throw errors::StorageConditionError("Нет свободной машины, которая подходит по условиям перевозки");
    }

    void DeliveryService::dispatch(const std::string& order_number, Route route, std::vector<warehouse::Reservation> lots,
                                   Vehicle& vehicle, staff::Driver& driver, common::Date today)
    {
        Shipment shipment(shipment_numbers_.next(), order_number, std::move(route), std::move(lots));

        shipment.dispatch(vehicle, driver, today);
        shipments_.push_back(std::move(shipment));
    }

    const Shipment& DeliveryService::find_shipment(const std::string& order_number) const
    {
        for(const Shipment& shipment : shipments_)
        {
            if(shipment.order_number() == order_number)
                return shipment;
        }

        throw errors::NotFoundError(std::format("Отгрузки по заказу {} нет", order_number));
    }

    Shipment& DeliveryService::shipment_of_order(const std::string& order_number)
    {
        for(Shipment& shipment : shipments_)
        {
            if(shipment.order_number() == order_number)
                return shipment;
        }

        throw errors::NotFoundError(std::format("Отгрузки по заказу {} нет", order_number));
    }

    void DeliveryService::complete(const std::string& order_number, staff::Driver& driver)
    {
        Shipment& shipment = shipment_of_order(order_number);
        Vehicle&  vehicle  = find_vehicle(shipment.vehicle_plate());

        shipment.complete(vehicle, driver);
    }

    common::Quantity DeliveryService::packs_shipped_from(const std::string& batch_number) const
    {
        common::Quantity total;

        for(const Shipment& shipment : shipments_)
            total += shipment.packs_from_batch(batch_number);

        return total;
    }

    int DeliveryService::service_vehicles()
    {
        int serviced_count = 0;

        for(const auto& vehicle : vehicles_)
        {
            if(!vehicle->needs_service() || vehicle->is_on_trip())
                continue;

            vehicle->complete_service();
            ++serviced_count;
        }

        return serviced_count;
    }
}
