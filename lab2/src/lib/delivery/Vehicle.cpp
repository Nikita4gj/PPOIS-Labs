module;

#include <cstdint>
#include <utility>
#include <format>
#include <string>
#include <vector>

module lab2.delivery.Vehicle;

import lab2.common.Quantity;
import lab2.delivery.Route;
import lab2.errors.Errors;
import lab2.catalog.Drug;
import lab2.common.Money;

namespace lab2::delivery {
    namespace {
        //* Цена километра в копейках: рефрижератор тратит топливо ещё и на холод
        constexpr std::int64_t VAN_KM_COST_KOPECKS   = 60;
        constexpr std::int64_t TRUCK_KM_COST_KOPECKS = 95;
    }

    Vehicle::Vehicle(std::string plate_number, common::Quantity capacity)
        : plate_number_(std::move(plate_number)),
          capacity_(capacity)
    {
        errors::require(!plate_number_.empty(), "У машины должен быть номер");
        errors::require(!capacity.is_zero(), "Вместимость машины должна быть больше нуля");
    }

    bool Vehicle::can_carry_all(const std::vector<const catalog::Drug*>& drugs) const noexcept
    {
        for(const catalog::Drug* drug : drugs)
        {
            if(!can_carry(*drug))
                return false;
        }

        return true;
    }

    bool Vehicle::can_fit(common::Quantity quantity) const noexcept
    {
        return quantity <= capacity_;
    }

    common::Money Vehicle::trip_cost(const Route& route) const
    {
        return cost_per_km().times(route.distance_km());
    }

    void Vehicle::start_trip()
    {
        if(is_on_trip_)
            throw errors::InvalidStateError(std::format("Машина {} уже в рейсе", plate_number_));

        if(needs_service())
            throw errors::InvalidStateError(std::format("Машине {} нужно обслуживание", plate_number_));

        is_on_trip_ = true;
    }

    void Vehicle::finish_trip(int distance_km)
    {
        if(!is_on_trip_)
            throw errors::InvalidStateError(std::format("Машина {} не в рейсе", plate_number_));

        km_since_service_ += distance_km;
        is_on_trip_        = false;
    }

    bool Vehicle::needs_service() const noexcept
    {
        return km_since_service_ >= SERVICE_INTERVAL_KM;
    }

    void Vehicle::complete_service() noexcept
    {
        km_since_service_ = 0;
    }

    Van::Van(std::string plate_number, common::Quantity capacity, bool has_safe_box)
        : Vehicle(std::move(plate_number), capacity),
          has_safe_box_(has_safe_box)
    {}

    bool Van::can_carry(const catalog::Drug& drug) const noexcept
    {
        switch(drug.storage_kind())
        {
            case catalog::StorageKind::cold: return false;
            case catalog::StorageKind::safe: return has_safe_box_;
            default:                         return true;
        }
    }

    common::Money Van::cost_per_km() const
    {
        return common::Money(VAN_KM_COST_KOPECKS);
    }

    RefrigeratedTruck::RefrigeratedTruck(std::string plate_number, common::Quantity capacity, double cabin_celsius)
        : Vehicle(std::move(plate_number), capacity),
          cabin_celsius_(cabin_celsius)
    {}

    bool RefrigeratedTruck::can_carry(const catalog::Drug& drug) const noexcept
    {
        switch(drug.storage_kind())
        {
            case catalog::StorageKind::cold: return !is_cooling_broken_ && drug.form().accepts_temperature(cabin_celsius_);
            case catalog::StorageKind::safe: return false;
            default:                         return true;
        }
    }

    common::Money RefrigeratedTruck::cost_per_km() const
    {
        return common::Money(TRUCK_KM_COST_KOPECKS);
    }

    void RefrigeratedTruck::set_cabin_temperature(double celsius)
    {
        if(is_cooling_broken_)
            throw errors::InvalidStateError(std::format("У рефрижератора {} сломано охлаждение", plate_number()));

        cabin_celsius_ = celsius;
    }

    void RefrigeratedTruck::report_cooling_fault() noexcept
    {
        is_cooling_broken_ = true;
    }

    void RefrigeratedTruck::repair_cooling() noexcept
    {
        is_cooling_broken_ = false;
    }
}
