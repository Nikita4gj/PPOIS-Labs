module;

#include <memory>
#include <string>
#include <vector>

export module lab2.staff.StaffRegistry;

import lab2.clients.Client;
import lab2.staff.Employee;

export namespace lab2::staff {
    //* Владеет сотрудниками. Списки отдельные, чтобы получить водителя водителем, а не Employee с dynamic_cast
    class StaffRegistry
    {
        private:
            //* Методы

            void ensure_id_is_free(const std::string& id) const;

        public:
            //* Методы

            void                                 hire             (std::unique_ptr<Manager> manager);
            void                                 hire             (std::unique_ptr<Storekeeper> storekeeper);
            void                                 hire             (std::unique_ptr<Driver> driver);
            void                                 fire             (const std::string& id);

            //* Указатели действуют, пока сотрудника не уволили
            [[nodiscard]] std::vector<Employee*> all              () const;
            [[nodiscard]] Employee&              find             (const std::string& id) const;
            [[nodiscard]] Storekeeper&           find_storekeeper (const std::string& id) const;
            [[nodiscard]] Driver&                find_driver      (const std::string& id) const;

            //* nullptr, если за клиентом никто не закреплён
            [[nodiscard]] Manager*               find_manager_of  (const clients::Client& client) const noexcept;

        private:
            //* Поля

            std::vector<std::unique_ptr<Manager>>     managers_;
            std::vector<std::unique_ptr<Storekeeper>> storekeepers_;
            std::vector<std::unique_ptr<Driver>>      drivers_;
    };
}
