module;

#include <utility>
#include <format>
#include <string>

module lab2.delivery.Route;

import lab2.common.Address;
import lab2.errors.Errors;

namespace lab2::delivery {
    namespace {
        constexpr int AVERAGE_SPEED_KMH = 60;
    }

    Route::Route(common::Address from, common::Address to, int distance_km)
        : from_(std::move(from)),
          to_(std::move(to)),
          distance_km_(distance_km)
    {
        errors::require(distance_km > 0, "Длина маршрута должна быть больше нуля");
    }

    void Route::add_stop(common::Address stop, int extra_km)
    {
        errors::require(extra_km >= 0, "Крюк до остановки не может быть отрицательным");

        stops_.push_back(std::move(stop));
        distance_km_ += extra_km;
    }

    //* Округление вверх: неполный час тоже занимает смену водителя
    int Route::travel_hours() const noexcept
    {
        return (distance_km_ + AVERAGE_SPEED_KMH - 1) / AVERAGE_SPEED_KMH;
    }

    bool Route::is_local() const noexcept
    {
        return from_.is_same_city(to_);
    }

    std::string Route::to_string() const
    {
        const std::string kind = is_local() ? "по городу" : "междугородний";

        return std::format("{} - {}, {} км, остановок: {}, {}", from_.city(), to_.city(), distance_km_, stops_.size(), kind);
    }
}
