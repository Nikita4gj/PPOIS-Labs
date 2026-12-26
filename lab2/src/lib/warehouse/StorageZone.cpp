module;

#include <optional>
#include <utility>
#include <format>
#include <string>

module lab2.warehouse.StorageZone;

import lab2.warehouse.StockItem;
import lab2.common.Quantity;
import lab2.staff.Employee;
import lab2.errors.Errors;
import lab2.quality.Batch;
import lab2.catalog.Drug;
import lab2.common.Money;
import lab2.common.Date;

namespace lab2::warehouse {
    namespace {
        constexpr double ROOM_MIN_CELSIUS = 15.0;
        constexpr double ROOM_MAX_CELSIUS = 25.0;
        constexpr double COLD_MIN_CELSIUS = 2.0;
        constexpr double COLD_MAX_CELSIUS = 8.0;
    }

    StorageZone::StorageZone(std::string code, common::Quantity capacity, double min_celsius, double max_celsius)
        : code_(std::move(code)),
          capacity_(capacity),
          log_(min_celsius, max_celsius)
    {
        errors::require(!code_.empty(), "У зоны склада должен быть код");
        errors::require(!capacity.is_zero(), "Вместимость зоны должна быть больше нуля");
    }

    bool StorageZone::is_ready() const noexcept
    {
        return log_.is_in_range();
    }

    void StorageZone::open_for(const staff::Storekeeper&)
    {}

    void StorageZone::record_temperature(double celsius)
    {
        log_.record(celsius);
    }

    void StorageZone::ensure_ready() const
    {
        if(!is_ready())
            throw errors::StorageConditionError(std::format("Зона {} не соответствует условиям хранения", code_));
    }

    common::Quantity StorageZone::used() const
    {
        common::Quantity total;

        for(const StockItem& item : items_)
            total += item.on_hand();

        return total;
    }

    bool StorageZone::can_fit(common::Quantity quantity) const
    {
        return used().packs() + quantity.packs() <= capacity_.packs();
    }

    void StorageZone::put(quality::Batch batch, common::Quantity quantity)
    {
        if(batch.drug().storage_kind() != kind())
            throw errors::StorageConditionError(std::format("Препарат {} нельзя хранить в зоне {}", batch.drug().name(), code_));

        ensure_ready();

        if(!can_fit(quantity))
            throw errors::CapacityError(std::format("В зоне {} нет места на {} уп.", code_, quantity.packs()));

        items_.emplace_back(std::move(batch), quantity);
    }

    StockItem* StorageZone::find_item(const std::string& batch_number) noexcept
    {
        for(StockItem& item : items_)
        {
            if(item.batch().number() == batch_number)
                return &item;
        }

        return nullptr;
    }

    common::Money StorageZone::write_off_unsellable(common::Date today)
    {
        common::Money loss;

        for(StockItem& item : items_)
        {
            if(item.batch().is_sellable(today))
                continue;

            const common::Quantity written_off = item.write_off_free();
            loss += item.batch().purchase_price().times(written_off.packs());
        }

        return loss;
    }

    std::string StorageZone::summary() const
    {
        const std::optional<double> average_celsius = log_.average();

        const std::string temperature = average_celsius.has_value() ? std::format("{:.1f} °C", *average_celsius) : "замеров нет";
        const std::string condition   = is_ready() ? "пригодна" : "не пригодна";

        return std::format("{} ({}): занято {} из {} уп., средняя температура: {}, {}",
                           code_, catalog::to_string(kind()), used().packs(), capacity_.packs(), temperature, condition);
    }

    RoomZone::RoomZone(std::string code, common::Quantity capacity, int max_humidity_percent)
        : StorageZone(std::move(code), capacity, ROOM_MIN_CELSIUS, ROOM_MAX_CELSIUS),
          max_humidity_percent_(max_humidity_percent)
    {
        errors::require(common::is_percent(max_humidity_percent), "Влажность должна быть от 0 до 100 процентов");
    }

    catalog::StorageKind RoomZone::kind() const noexcept
    {
        return catalog::StorageKind::room;
    }

    bool RoomZone::is_ready() const noexcept
    {
        return StorageZone::is_ready() && humidity_percent_ <= max_humidity_percent_;
    }

    void RoomZone::record_humidity(int percent)
    {
        errors::require(common::is_percent(percent), "Влажность должна быть от 0 до 100 процентов");

        humidity_percent_ = percent;
    }

    ColdZone::ColdZone(std::string code, common::Quantity capacity, int max_violations)
        : StorageZone(std::move(code), capacity, COLD_MIN_CELSIUS, COLD_MAX_CELSIUS),
          max_violations_(max_violations)
    {
        errors::require(max_violations >= 0, "Допустимое число нарушений не может быть отрицательным");
    }

    catalog::StorageKind ColdZone::kind() const noexcept
    {
        return catalog::StorageKind::cold;
    }

    bool ColdZone::is_ready() const noexcept
    {
        return StorageZone::is_ready() && log().violations_count() <= max_violations_;
    }

    void ColdZone::complete_service(double celsius_after_repair)
    {
        log().clear();
        log().record(celsius_after_repair);
    }

    SafeZone::SafeZone(std::string code, common::Quantity capacity)
        : StorageZone(std::move(code), capacity, ROOM_MIN_CELSIUS, ROOM_MAX_CELSIUS)
    {}

    catalog::StorageKind SafeZone::kind() const noexcept
    {
        return catalog::StorageKind::safe;
    }

    void SafeZone::open_for(const staff::Storekeeper& storekeeper)
    {
        if(!storekeeper.has_safe_access())
            throw errors::AccessDeniedError(std::format("У сотрудника {} нет допуска к сейфу", storekeeper.full_name()));

        access_journal_.push_back(storekeeper.id());
    }
}
