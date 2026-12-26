module;

#include <cstdint>
#include <utility>
#include <format>
#include <string>

module lab2.staff.Employee;

import lab2.clients.Client;
import lab2.errors.Errors;
import lab2.common.Money;
import lab2.common.Date;

namespace lab2::staff {
    namespace {
        constexpr int DAYS_IN_YEAR = 365;

        //* Премии в копейках: 5 рублей за собранный заказ и 20 копеек за километр
        constexpr std::int64_t PICKING_BONUS_KOPECKS = 500;
        constexpr std::int64_t KM_BONUS_KOPECKS      = 20;
    }

    Employee::Employee(std::string id, std::string full_name, common::Date hired, common::Money base_salary)
        : id_(std::move(id)),
          full_name_(std::move(full_name)),
          hired_(hired),
          base_salary_(base_salary)
    {
        errors::require(!id_.empty() && !full_name_.empty(), "У сотрудника должны быть табельный номер и имя");
        errors::require(base_salary.is_positive(), "Оклад должен быть больше нуля");
    }

    void Employee::ensure_can_leave() const
    {}

    common::Money Employee::salary() const
    {
        return base_salary_ + bonus();
    }

    void Employee::raise_salary(int percent)
    {
        errors::require(percent > 0, "Оклад повышают на положительный процент");

        base_salary_ += base_salary_.percent(percent);
    }

    int Employee::experience_years(common::Date today) const
    {
        errors::require(hired_ <= today, "Сотрудник ещё не принят на работу");

        return hired_.days_until(today) / DAYS_IN_YEAR;
    }

    Manager::Manager(std::string id, std::string full_name, common::Date hired, common::Money base_salary, int commission_percent)
        : Employee(std::move(id), std::move(full_name), hired, base_salary),
          commission_percent_(commission_percent)
    {
        errors::require(common::is_percent(commission_percent), "Процент с продаж должен быть от 0 до 100");
    }

    std::string Manager::position() const
    {
        return "менеджер";
    }

    common::Money Manager::bonus() const
    {
        return month_sales_.percent(commission_percent_);
    }

    void Manager::start_new_month()
    {
        month_sales_ = common::Money();
    }

    void Manager::assign_client(const clients::Client& client)
    {
        if(serves(client))
            throw errors::DuplicateError(std::format("Клиент {} уже закреплён за менеджером", client.id()));

        client_ids_.push_back(client.id());
    }

    bool Manager::serves(const clients::Client& client) const noexcept
    {
        for(const std::string& client_id : client_ids_)
        {
            if(client_id == client.id())
                return true;
        }

        return false;
    }

    void Manager::register_sale(common::Money amount)
    {
        errors::require(amount.is_positive(), "Сумма продажи должна быть больше нуля");

        month_sales_ += amount;
    }

    std::string Storekeeper::position() const
    {
        return "кладовщик";
    }

    common::Money Storekeeper::bonus() const
    {
        return common::Money(PICKING_BONUS_KOPECKS).times(picked_orders_);
    }

    void Storekeeper::start_new_month()
    {
        picked_orders_ = 0;
    }

    void Storekeeper::grant_safe_access() noexcept
    {
        has_safe_access_ = true;
    }

    void Storekeeper::revoke_safe_access() noexcept
    {
        has_safe_access_ = false;
    }

    void Storekeeper::register_picking() noexcept
    {
        ++picked_orders_;
    }

    Driver::Driver(std::string id, std::string full_name, common::Date hired, common::Money base_salary, common::Date license_valid_until)
        : Employee(std::move(id), std::move(full_name), hired, base_salary),
          license_valid_until_(license_valid_until)
    {}

    std::string Driver::position() const
    {
        return "водитель";
    }

    common::Money Driver::bonus() const
    {
        return common::Money(KM_BONUS_KOPECKS).times(month_km_);
    }

    void Driver::start_new_month()
    {
        month_km_ = 0;
    }

    void Driver::ensure_can_leave() const
    {
        if(is_on_trip_)
            throw errors::InvalidStateError(std::format("Водитель {} в рейсе, уволить его нельзя", full_name()));
    }

    void Driver::ensure_can_drive(common::Date today, int trip_hours) const
    {
        if(today > license_valid_until_)
            throw errors::LicenseError(std::format("У водителя {} истекли права", full_name()));

        if(is_on_trip_)
            throw errors::InvalidStateError(std::format("Водитель {} уже в рейсе", full_name()));

        errors::require(trip_hours <= MAX_TRIP_HOURS, "Рейс не укладывается в одну смену водителя");
    }

    void Driver::start_trip(common::Date today, int trip_hours)
    {
        ensure_can_drive(today, trip_hours);

        is_on_trip_ = true;
    }

    void Driver::finish_trip(int distance_km)
    {
        if(!is_on_trip_)
            throw errors::InvalidStateError(std::format("Водитель {} не в рейсе", full_name()));

        month_km_   += distance_km;
        is_on_trip_  = false;
    }
}
