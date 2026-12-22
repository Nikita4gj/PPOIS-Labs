#include <gtest/gtest.h>

#include <vector>

import lab2.staff.Employee;
import lab2.errors.Errors;
import lab2.staff.Payroll;
import lab2.common.Money;
import lab2.test_data;

using lab2::staff::Employee;
using lab2::staff::Payroll;

using lab2::common::Money;

namespace errors = lab2::errors;
namespace test   = lab2::test;

TEST(PayrollTest, NetSalaryIsWithoutDeductions)
{
    const Payroll payroll(13, 1);
    const auto    employee = test::make_storekeeper();

    EXPECT_EQ(payroll.deductions_from(*employee), Money::from_rubles(140));
    EXPECT_EQ(payroll.net_salary(*employee),      Money::from_rubles(860));
}

TEST(PayrollTest, CloseMonthPaysAndResetsBonuses)
{
    Payroll    payroll(13, 1);
    const auto storekeeper = test::make_storekeeper();
    const auto manager     = test::make_manager();
    storekeeper->register_picking();

    const std::vector<Employee*> employees{ storekeeper.get(), manager.get() };

    EXPECT_EQ(payroll.month_total(employees), Money::from_rubles(2005));

    payroll.close_month(employees);

    EXPECT_EQ(payroll.paid_total(), Money::from_rubles(2005));
    EXPECT_EQ(storekeeper->bonus(), Money());
}

TEST(PayrollTest, RejectsWrongRates)
{
    EXPECT_THROW(Payroll(-1, 1),  errors::InvalidValueError);
    EXPECT_THROW(Payroll(60, 41), errors::InvalidValueError);
}
