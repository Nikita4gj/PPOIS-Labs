module;

#include <memory>
#include <string>
#include <vector>

export module lab2.warehouse.Warehouse;

import lab2.warehouse.Reservation;
import lab2.warehouse.StorageZone;
import lab2.warehouse.StockItem;
import lab2.common.Quantity;
import lab2.common.Address;
import lab2.staff.Employee;
import lab2.quality.Batch;
import lab2.catalog.Drug;
import lab2.common.Money;
import lab2.common.Date;

export namespace lab2::warehouse {
    class Warehouse
    {
        private:
            //* Методы

            [[nodiscard]] StorageZone&             zone_of               (const std::string& batch_number);
            [[nodiscard]] StockItem&               stock_item            (const std::string& batch_number);
            [[nodiscard]] StorageZone&             zone_for              (const catalog::Drug& drug, common::Quantity quantity);

            //* Партии препарата, годные к продаже, сначала та, у которой срок истекает раньше
            [[nodiscard]] std::vector<StockItem*>  items_by_expiry       (const catalog::Drug& drug, common::Date today);

            void                                   check_before_shipping (const Reservation& lot, const staff::Storekeeper& storekeeper,
                                                                          common::Date today);
            [[nodiscard]] std::vector<Reservation> reservations_of       (const std::string& order_number) const;
            void                                   forget_reservations   (const std::string& order_number);

        public:
            //* Создание и копирование

            Warehouse(std::string name, common::Address address);

            //* Доступ

            [[nodiscard]] const std::string&                               name         () const noexcept { return name_; }
            [[nodiscard]] const common::Address&                           address      () const noexcept { return address_; }
            [[nodiscard]] const std::vector<std::unique_ptr<StorageZone>>& zones        () const noexcept { return zones_; }
            [[nodiscard]] const std::vector<Reservation>&                  reservations () const noexcept { return reservations_; }

            //* Методы

            void                                   add_zone             (std::unique_ptr<StorageZone> zone);
            void                                   record_temperature   (const std::string& zone_code, double celsius);

            void                                   accept               (quality::Batch batch, common::Quantity quantity, common::Date today);
            [[nodiscard]] common::Quantity         available            (const catalog::Drug& drug, common::Date today) const;
            void                                   ensure_available     (const catalog::Drug& drug, common::Quantity quantity,
                                                                         common::Date today) const;

            void                                   reserve              (const std::string& order_number, const catalog::Drug& drug,
                                                                         common::Quantity quantity, common::Date today);
            void                                   release              (const std::string& order_number);

            //* Возвращает отгруженные части партий: по ним потом видно, куда ушла отозванная партия
            std::vector<Reservation>               ship                 (const std::string& order_number, const staff::Storekeeper& storekeeper,
                                                                         common::Date today);

            //* Возвращает номера заказов, под которые партия была зарезервирована
            std::vector<std::string>               recall               (const std::string& batch_number);
            common::Money                          write_off_unsellable (common::Date today);

            [[nodiscard]] common::Quantity         on_hand              (const std::string& batch_number) const;
            void                                   correct_stock        (const std::string& batch_number, common::Quantity counted);
            [[nodiscard]] common::Money            stock_value          () const;
            [[nodiscard]] std::vector<std::string> expiring_batches     (common::Date today, int days) const;

        private:
            //* Поля

            std::string                               name_;
            common::Address                           address_;
            std::vector<std::unique_ptr<StorageZone>> zones_;
            std::vector<Reservation>                  reservations_;
    };
}
