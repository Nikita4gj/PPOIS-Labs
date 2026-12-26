module;

#include <vector>

module lab2.staff.Payroll;

import lab2.staff.Employee;
import lab2.errors.Errors;
import lab2.common.Money;

namespace lab2::staff {
    Payroll::Payroll(int income_tax_percent, int pension_percent)
        : income_tax_percent_(income_tax_percent),
          pension_percent_(pension_percent)
    {
        errors::require(income_tax_percent >= 0 && pension_percent >= 0, "Ставка удержания не может быть отрицательной");
        errors::require(common::is_percent(income_tax_percent + pension_percent), "Удержания не могут превышать зарплату");
    }

    common::Money Payroll::deductions_from(const Employee& employee) const
    {
        const common::Money gross = employee.salary();

        return gross.percent(income_tax_percent_) + gross.percent(pension_percent_);
    }

    common::Money Payroll::net_salary(const Employee& employee) const
    {
        return employee.salary() - deductions_from(employee);
    }

    common::Money Payroll::month_total(const std::vector<Employee*>& employees) const
    {
        common::Money total;

        for(const Employee* employee : employees)
            total += employee->salary();

        return total;
    }

    void Payroll::close_month(const std::vector<Employee*>& employees)
    {
        paid_total_ += month_total(employees);

        for(Employee* employee : employees)
            employee->start_new_month();
    }
}
