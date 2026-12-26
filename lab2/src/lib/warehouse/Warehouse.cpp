module;

#include <algorithm>
#include <utility>
#include <format>
#include <memory>
#include <string>
#include <vector>

module lab2.warehouse.Warehouse;

import lab2.warehouse.Reservation;
import lab2.warehouse.StorageZone;
import lab2.warehouse.StockItem;
import lab2.common.Quantity;
import lab2.common.Address;
import lab2.staff.Employee;
import lab2.errors.Errors;
import lab2.quality.Batch;
import lab2.catalog.Drug;
import lab2.common.Money;
import lab2.common.Date;

namespace lab2::warehouse {
    Warehouse::Warehouse(std::string name, common::Address address)
        : name_(std::move(name)),
          address_(std::move(address))
    {
        errors::require(!name_.empty(), "У склада должно быть название");
    }

    StorageZone& Warehouse::zone_of(const std::string& batch_number)
    {
        for(const auto& zone : zones_)
        {
            if(zone->find_item(batch_number) != nullptr)
                return *zone;
        }

        throw errors::NotFoundError(std::format("Партии {} нет на складе", batch_number));
    }

    StockItem& Warehouse::stock_item(const std::string& batch_number)
    {
        StorageZone& zone = zone_of(batch_number);

        return *zone.find_item(batch_number);
    }

    StorageZone& Warehouse::zone_for(const catalog::Drug& drug, common::Quantity quantity)
    {
        const catalog::StorageKind needed_kind = drug.storage_kind();

        for(const auto& zone : zones_)
        {
            if(zone->kind() == needed_kind && zone->can_fit(quantity))
                return *zone;
        }

        throw errors::CapacityError(std::format("Нет свободного места, нужна зона: {}", catalog::to_string(needed_kind)));
    }

    std::vector<StockItem*> Warehouse::items_by_expiry(const catalog::Drug& drug, common::Date today)
    {
        std::vector<StockItem*> items;

        for(const auto& zone : zones_)
        {
            for(const StockItem& item : zone->items())
            {
                //* items() отдаёт только константные остатки, изменяемый берём через find_item
                if(item.batch().drug().sku() == drug.sku() && item.batch().is_sellable(today))
                    items.push_back(zone->find_item(item.batch().number()));
            }
        }

        const auto expires_earlier = [](const StockItem* first, const StockItem* second) noexcept
        {
            return first->batch().expires_on() < second->batch().expires_on();
        };

        std::ranges::stable_sort(items, expires_earlier);

        return items;
    }

    void Warehouse::add_zone(std::unique_ptr<StorageZone> zone)
    {
        errors::require(zone != nullptr, "Нельзя добавить пустую зону");

        for(const auto& existing : zones_)
        {
            if(existing->code() == zone->code())
                throw errors::DuplicateError(std::format("Зона {} уже есть на складе", zone->code()));
        }

        zones_.push_back(std::move(zone));
    }

    void Warehouse::record_temperature(const std::string& zone_code, double celsius)
    {
        for(const auto& zone : zones_)
        {
            if(zone->code() == zone_code)
            {
                zone->record_temperature(celsius);
                return;
            }
        }

        throw errors::NotFoundError(std::format("Зоны {} нет на складе", zone_code));
    }

    void Warehouse::accept(quality::Batch batch, common::Quantity quantity, common::Date today)
    {
        errors::require(!quantity.is_zero(), "Нельзя принять ноль упаковок");
        batch.ensure_sellable(today);

        for(const auto& zone : zones_)
        {
            if(zone->find_item(batch.number()) != nullptr)
                throw errors::DuplicateError(std::format("Партия {} уже принята на склад", batch.number()));
        }

        StorageZone& zone = zone_for(batch.drug(), quantity);
        zone.put(std::move(batch), quantity);
    }

    common::Quantity Warehouse::available(const catalog::Drug& drug, common::Date today) const
    {
        common::Quantity total;

        for(const auto& zone : zones_)
        {
            for(const StockItem& item : zone->items())
            {
                if(item.batch().drug().sku() == drug.sku() && item.batch().is_sellable(today))
                    total += item.available();
            }
        }

        return total;
    }

    void Warehouse::ensure_available(const catalog::Drug& drug, common::Quantity quantity, common::Date today) const
    {
        const common::Quantity in_stock = available(drug, today);

        if(in_stock < quantity)
            throw errors::InsufficientStockError(drug.name(), quantity.packs(), in_stock.packs());
    }

    //* FEFO (first expired, first out): заказ набирается с партий, у которых срок истекает раньше
    void Warehouse::reserve(const std::string& order_number, const catalog::Drug& drug, common::Quantity quantity, common::Date today)
    {
        ensure_available(drug, quantity, today);

        common::Quantity left = quantity;

        for(StockItem* item : items_by_expiry(drug, today))
        {
            const common::Quantity taken = std::min(left, item->available());

            if(taken.is_zero())
                continue;

            item->reserve(taken);
            reservations_.emplace_back(order_number, item->batch().number(), taken);
            left -= taken;
        }
    }

    std::vector<Reservation> Warehouse::reservations_of(const std::string& order_number) const
    {
        std::vector<Reservation> result;

        for(const Reservation& reservation : reservations_)
        {
            if(reservation.belongs_to(order_number))
                result.push_back(reservation);
        }

        return result;
    }

    void Warehouse::forget_reservations(const std::string& order_number)
    {
        const auto is_for_order = [&order_number](const Reservation& reservation) noexcept { return reservation.belongs_to(order_number); };

        std::erase_if(reservations_, is_for_order);
    }

    void Warehouse::release(const std::string& order_number)
    {
        for(const Reservation& reservation : reservations_of(order_number))
            stock_item(reservation.batch_number()).release(reservation.quantity());

        forget_reservations(order_number);
    }

    void Warehouse::check_before_shipping(const Reservation& lot, const staff::Storekeeper& storekeeper, common::Date today)
    {
        StorageZone& zone = zone_of(lot.batch_number());

        zone.ensure_ready();
        zone.open_for(storekeeper);
        stock_item(lot.batch_number()).batch().ensure_sellable(today);
    }

    std::vector<Reservation> Warehouse::ship(const std::string& order_number, const staff::Storekeeper& storekeeper, common::Date today)
    {
        std::vector<Reservation> lots = reservations_of(order_number);

        if(lots.empty())
            throw errors::NotFoundError(std::format("Для заказа {} на складе ничего не отложено", order_number));

        //* Сначала все проверки, потом изменения: если одна партия не проходит, остатки не тронуты
        for(const Reservation& lot : lots)
            check_before_shipping(lot, storekeeper, today);

        for(const Reservation& lot : lots)
            stock_item(lot.batch_number()).ship(lot.quantity());

        forget_reservations(order_number);

        return lots;
    }

    std::vector<std::string> Warehouse::recall(const std::string& batch_number)
    {
        stock_item(batch_number).recall_batch();

        std::vector<std::string> affected_orders;

        for(const Reservation& reservation : reservations_)
        {
            if(reservation.is_from_batch(batch_number))
                affected_orders.push_back(reservation.order_number());
        }

        return affected_orders;
    }

    common::Money Warehouse::write_off_unsellable(common::Date today)
    {
        common::Money loss;

        for(const auto& zone : zones_)
            loss += zone->write_off_unsellable(today);

        return loss;
    }

    common::Quantity Warehouse::on_hand(const std::string& batch_number) const
    {
        for(const auto& zone : zones_)
        {
            const StockItem* item = zone->find_item(batch_number);

            if(item != nullptr)
                return item->on_hand();
        }

        throw errors::NotFoundError(std::format("Партии {} нет на складе", batch_number));
    }

    void Warehouse::correct_stock(const std::string& batch_number, common::Quantity counted)
    {
        stock_item(batch_number).correct_to(counted);
    }

    common::Money Warehouse::stock_value() const
    {
        common::Money total;

        for(const auto& zone : zones_)
        {
            for(const StockItem& item : zone->items())
                total += item.batch().purchase_price().times(item.on_hand().packs());
        }

        return total;
    }

    std::vector<std::string> Warehouse::expiring_batches(common::Date today, int days) const
    {
        const common::Date       deadline = today.plus_days(days);
        std::vector<std::string> batch_numbers;

        for(const auto& zone : zones_)
        {
            for(const StockItem& item : zone->items())
            {
                if(!item.on_hand().is_zero() && item.batch().expires_on() <= deadline)
                    batch_numbers.push_back(item.batch().number());
            }
        }

        return batch_numbers;
    }
}
