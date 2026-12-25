module;

#include <utility>
#include <format>
#include <memory>
#include <string>
#include <vector>

module lab2.staff.StaffRegistry;

import lab2.clients.Client;
import lab2.staff.Employee;
import lab2.errors.Errors;

namespace lab2::staff {
    void StaffRegistry::ensure_id_is_free(const std::string& id) const
    {
        for(const Employee* employee : all())
        {
            if(employee->id() == id)
                throw errors::DuplicateError(std::format("Табельный номер {} уже занят", id));
        }
    }

    void StaffRegistry::hire(std::unique_ptr<Manager> manager)
    {
        errors::require(manager != nullptr, "Нельзя принять пустого сотрудника");
        ensure_id_is_free(manager->id());

        managers_.push_back(std::move(manager));
    }

    void StaffRegistry::hire(std::unique_ptr<Storekeeper> storekeeper)
    {
        errors::require(storekeeper != nullptr, "Нельзя принять пустого сотрудника");
        ensure_id_is_free(storekeeper->id());

        storekeepers_.push_back(std::move(storekeeper));
    }

    void StaffRegistry::hire(std::unique_ptr<Driver> driver)
    {
        errors::require(driver != nullptr, "Нельзя принять пустого сотрудника");
        ensure_id_is_free(driver->id());

        drivers_.push_back(std::move(driver));
    }

    void StaffRegistry::fire(const std::string& id)
    {
        find(id).ensure_can_leave();

        //* Копия: id мог быть ссылкой на поле того самого сотрудника, которого сейчас удалят
        //* NOLINTNEXTLINE(performance-unnecessary-copy-initialization): без копии здесь было бы чтение удалённой памяти
        const std::string fired_id    = id;
        const auto        is_fired_id = [&fired_id](const auto& employee) noexcept { return employee->id() == fired_id; };

        std::erase_if(managers_,     is_fired_id);
        std::erase_if(storekeepers_, is_fired_id);
        std::erase_if(drivers_,      is_fired_id);
    }

    std::vector<Employee*> StaffRegistry::all() const
    {
        std::vector<Employee*> employees;
        employees.reserve(managers_.size() + storekeepers_.size() + drivers_.size());

        for(const auto& manager : managers_)
            employees.push_back(manager.get());

        for(const auto& storekeeper : storekeepers_)
            employees.push_back(storekeeper.get());

        for(const auto& driver : drivers_)
            employees.push_back(driver.get());

        return employees;
    }

    Employee& StaffRegistry::find(const std::string& id) const
    {
        for(Employee* employee : all())
        {
            if(employee->id() == id)
                return *employee;
        }

        throw errors::NotFoundError(std::format("Сотрудника {} нет", id));
    }

    Storekeeper& StaffRegistry::find_storekeeper(const std::string& id) const
    {
        for(const auto& storekeeper : storekeepers_)
        {
            if(storekeeper->id() == id)
                return *storekeeper;
        }

        throw errors::NotFoundError(std::format("Кладовщика {} нет", id));
    }

    Driver& StaffRegistry::find_driver(const std::string& id) const
    {
        for(const auto& driver : drivers_)
        {
            if(driver->id() == id)
                return *driver;
        }

        throw errors::NotFoundError(std::format("Водителя {} нет", id));
    }

    Manager* StaffRegistry::find_manager_of(const clients::Client& client) const noexcept
    {
        for(const auto& manager : managers_)
        {
            if(manager->serves(client))
                return manager.get();
        }

        return nullptr;
    }
}
