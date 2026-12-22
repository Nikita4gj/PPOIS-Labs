module;

#include <string>
#include <vector>

export module lab2.warehouse.StorageZone;

import lab2.warehouse.TemperatureLog;
import lab2.warehouse.StockItem;
import lab2.common.Quantity;
import lab2.staff.Employee;
import lab2.quality.Batch;
import lab2.catalog.Drug;
import lab2.common.Money;
import lab2.common.Date;

export namespace lab2::warehouse {
    //* Общее для всех зон: вместимость, журнал температуры и список партий.
    //* Наследники решают, что в них можно хранить, пригодна ли зона и кого в неё пускать
    class StorageZone
    {
        public:
            //* Создание и копирование

            StorageZone(std::string code, common::Quantity capacity, double min_celsius, double max_celsius);

            StorageZone            (const StorageZone&) = delete;
            StorageZone& operator= (const StorageZone&) = delete;

            virtual ~StorageZone() = default;

            //* Доступ

            [[nodiscard]] const std::string&            code  () const noexcept { return code_; }
            [[nodiscard]] const std::vector<StockItem>& items () const noexcept { return items_; }

            //* Методы

            [[nodiscard]] virtual catalog::StorageKind kind                 () const noexcept = 0;
            [[nodiscard]] virtual bool                 is_ready             () const noexcept;

            //* По умолчанию вход свободный, сейф проверяет допуск
            virtual void                               open_for             (const staff::Storekeeper& storekeeper);

            void                                       record_temperature   (double celsius);
            void                                       ensure_ready         () const;
            [[nodiscard]] common::Quantity             used                 () const;
            [[nodiscard]] bool                         can_fit              (common::Quantity quantity) const;
            void                                       put                  (quality::Batch batch, common::Quantity quantity);

            //* nullptr, если такой партии в зоне нет. Указатель действует до следующего put
            [[nodiscard]] StockItem*                   find_item            (const std::string& batch_number) noexcept;

            //* Возвращает закупочную стоимость списанного
            common::Money                              write_off_unsellable (common::Date today);
            [[nodiscard]] std::string                  summary              () const;

        protected:
            //* Доступ

            [[nodiscard]] TemperatureLog&       log ()       noexcept { return log_; }
            [[nodiscard]] const TemperatureLog& log () const noexcept { return log_; }

        private:
            //* Поля

            std::string            code_;
            common::Quantity       capacity_;
            TemperatureLog         log_;
            std::vector<StockItem> items_;
    };

    class RoomZone final : public StorageZone
    {
        public:
            //* Создание и копирование

            RoomZone(std::string code, common::Quantity capacity, int max_humidity_percent);

            //* Методы

            [[nodiscard]] catalog::StorageKind kind            () const noexcept override;
            [[nodiscard]] bool                 is_ready        () const noexcept override;
            void                               record_humidity (int percent);

        private:
            //* Поля

            int max_humidity_percent_;
            int humidity_percent_ = 0;
    };

    class ColdZone final : public StorageZone
    {
        public:
            //* Создание и копирование

            ColdZone(std::string code, common::Quantity capacity, int max_violations);

            //* Методы

            [[nodiscard]] catalog::StorageKind kind             () const noexcept override;

            //* Холодильник, который часто нагревался, не годится, даже если сейчас в нём холодно
            [[nodiscard]] bool                 is_ready         () const noexcept override;
            void                               complete_service (double celsius_after_repair);

        private:
            //* Поля

            int max_violations_;
    };

    class SafeZone final : public StorageZone
    {
        public:
            //* Создание и копирование

            SafeZone(std::string code, common::Quantity capacity);

            //* Доступ

            [[nodiscard]] const std::vector<std::string>& access_journal() const noexcept { return access_journal_; }

            //* Методы

            [[nodiscard]] catalog::StorageKind kind     () const noexcept override;
            void                               open_for (const staff::Storekeeper& storekeeper) override;

        private:
            //* Поля

            std::vector<std::string> access_journal_;
    };
}
