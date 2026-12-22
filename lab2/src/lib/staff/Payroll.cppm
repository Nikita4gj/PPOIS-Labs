module;

#include <vector>

export module lab2.staff.Payroll;

import lab2.staff.Employee;
import lab2.common.Money;

export namespace lab2::staff {
    class Payroll
    {
        public:
            //* Создание и копирование

            Payroll(int income_tax_percent, int pension_percent);

            //* Доступ

            [[nodiscard]] common::Money paid_total() const noexcept { return paid_total_; }

            //* Методы

            [[nodiscard]] common::Money deductions_from (const Employee& employee) const;
            [[nodiscard]] common::Money net_salary      (const Employee& employee) const;
            [[nodiscard]] common::Money month_total     (const std::vector<Employee*>& employees) const;
            void                        close_month     (const std::vector<Employee*>& employees);

        private:
            //* Поля

            int           income_tax_percent_;
            int           pension_percent_;
            common::Money paid_total_;
    };
}
