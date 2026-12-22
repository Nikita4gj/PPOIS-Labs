module;

#include <string>
#include <vector>

export module lab2.staff.Employee;

import lab2.clients.Client;
import lab2.common.Money;
import lab2.common.Date;

export namespace lab2::staff {
    //* Зарплата у всех считается одинаково: оклад плюс премия. Отличается только премия
    class Employee
    {
        public:
            //* Создание и копирование

            Employee(std::string id, std::string full_name, common::Date hired, common::Money base_salary);

            Employee            (const Employee&) = delete;
            Employee& operator= (const Employee&) = delete;

            virtual ~Employee() = default;

            //* Доступ

            [[nodiscard]] const std::string& id        () const noexcept { return id_; }
            [[nodiscard]] const std::string& full_name () const noexcept { return full_name_; }

            //* Методы

            [[nodiscard]] virtual std::string   position         () const = 0;
            [[nodiscard]] virtual common::Money bonus            () const = 0;

            //* Обнуляет показатели, по которым считалась премия
            virtual void                        start_new_month  () = 0;

            //* По умолчанию уволить можно всегда, водителя нельзя уволить в рейсе
            virtual void                        ensure_can_leave () const;

            [[nodiscard]] common::Money         salary           () const;
            void                                raise_salary     (int percent);
            [[nodiscard]] int                   experience_years (common::Date today) const;

        private:
            //* Поля

            std::string   id_;
            std::string   full_name_;
            common::Date  hired_;
            common::Money base_salary_;
    };

    class Manager final : public Employee
    {
        public:
            //* Создание и копирование

            Manager(std::string id, std::string full_name, common::Date hired, common::Money base_salary, int commission_percent);

            //* Методы

            [[nodiscard]] std::string   position        () const override;
            [[nodiscard]] common::Money bonus           () const override;
            void                        start_new_month () override;

            void                        assign_client   (const clients::Client& client);
            [[nodiscard]] bool          serves          (const clients::Client& client) const noexcept;
            void                        register_sale   (common::Money amount);

        private:
            //* Поля

            int                      commission_percent_;
            common::Money            month_sales_;
            std::vector<std::string> client_ids_;
    };

    class Storekeeper final : public Employee
    {
        public:
            //* Создание и копирование

            using Employee::Employee;

            //* Доступ

            [[nodiscard]] bool has_safe_access() const noexcept { return has_safe_access_; }

            //* Методы

            [[nodiscard]] std::string   position           () const override;
            [[nodiscard]] common::Money bonus              () const override;
            void                        start_new_month    () override;

            void                        grant_safe_access  () noexcept;
            void                        revoke_safe_access () noexcept;
            void                        register_picking   () noexcept;

        private:
            //* Поля

            bool has_safe_access_ = false;
            int  picked_orders_   = 0;
    };

    class Driver final : public Employee
    {
        public:
            //* Константы

            //* Дольше водителю нельзя быть за рулём за одну смену
            static constexpr int MAX_TRIP_HOURS = 9;

            //* Создание и копирование

            Driver(std::string id, std::string full_name, common::Date hired, common::Money base_salary, common::Date license_valid_until);

            //* Методы

            [[nodiscard]] std::string   position         () const override;
            [[nodiscard]] common::Money bonus            () const override;
            void                        start_new_month  () override;
            void                        ensure_can_leave () const override;

            void                        ensure_can_drive (common::Date today, int trip_hours) const;
            void                        start_trip       (common::Date today, int trip_hours);
            void                        finish_trip      (int distance_km);

        private:
            //* Поля

            common::Date license_valid_until_;
            bool         is_on_trip_ = false;
            int          month_km_   = 0;
    };
}
